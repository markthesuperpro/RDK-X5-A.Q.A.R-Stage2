//===========================================
#include <Arduino.h>
#include <vector>
//===========================================
#include <ESP32Servo.h>
//===========================================
#include <micro_ros_arduino.h>
#include <rcl/rcl.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>
#include <rcl/error_handling.h>
#include <rmw/error_handling.h>
#include <std_msgs/msg/string.h>
#include <std_msgs/msg/bool.h>

#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <limits.h>

#define COMMAND_BUFFER_SIZE 128

//===========================================

struct Servos {
    String name;
    Servo pin;
    bool Use = false;
};

const int servo_pin[4][3] = {
  {18, 19, 23},   // Leg 0 front right {18, 19, 21},  
  {15, 16, 17},   // Leg 1 back right
  {32, 33, 14},   // Leg 2 front left
  {25, 26, 27}    // Leg 3 back left
};

const int cal_servo_pin[4][3] = {
  {7, 6, 6},   // Leg 0
  {-1, 0, 4},   // Leg 1
  {7, 4, 10},   // Leg 2
  {0, 0, 0}    // Leg 3
};

const float length_a    = 55;
const float length_b    = 77.5;
const float length_c    = 27.5;
const float length_side = 71;
const float z_absolute  = -28;
const float z_default = -50, z_up = -30, z_boot = z_absolute;
const float x_default = 62,  x_offset = 0;
const float y_start   = 0,   y_step   = 40;
const float y_default = x_default;

volatile float site_now[4][3];
volatile float site_expect[4][3];
float temp_speed[4][3];
float move_speed;
float speed_multiple    = 1.5;
const float spot_turn_speed  = 4;
const float leg_move_speed   = 8;
const float body_move_speed  = 3;
const float stand_seat_speed = 1;
volatile int rest_counter;
const float KEEP = 255;
const float pi   = 3.1415926;

const float temp_a     = sqrt(pow(2 * x_default + length_side, 2) + pow(y_step, 2));
const float temp_b     = 2 * (y_start + y_step) + length_side;
const float temp_c     = sqrt(pow(2 * x_default + length_side, 2) + pow(2 * y_start + y_step + length_side, 2));
const float temp_alpha = acos((pow(temp_a, 2) + pow(temp_b, 2) - pow(temp_c, 2)) / 2 / temp_a / temp_b);
const float turn_x1 = (temp_a - length_side) / 2;
const float turn_y1 = y_start + y_step / 2;
const float turn_x0 = turn_x1 - temp_b * cos(temp_alpha);
const float turn_y0 = temp_b * sin(temp_alpha) - turn_y1 - length_side;

bool publish_allow = true;

Servos servos[16];
Servo servo[4][3];

//===========================================

std::vector<int> Servo_pins;

rcl_node_t node;
rcl_subscription_t subscriber;

rclc_support_t support;
rclc_executor_t executor;
rcl_allocator_t allocator;
rcl_publisher_t Availability_publisher;

std_msgs__msg__String received_msg;
std_msgs__msg__Bool availability_msg;

char commandBuffer[COMMAND_BUFFER_SIZE];

char wifi_ssid[] = "****";
char wifi_password[] = "****";
char agent_ip[] = "192.168.1.**";

const uint32_t agent_port = ****;

//===========================================

void cartesian_to_polar(volatile float &alpha, volatile float &beta, volatile float &gamma,
                        volatile float x, volatile float y, volatile float z);
void polar_to_servo(int leg, float alpha, float beta, float gamma);
void set_site(int leg, float x, float y, float z);
void wait_all_reach(void);
void executeCommand(char cmd);

void sit(void);
void stand(void);
void turn_left(unsigned int step);
void turn_right(unsigned int step);
void step_forward(unsigned int step);
void step_back(unsigned int step);

bool availability_publisher_ready = false;

void publish_request() {
  if (availability_publisher_ready) {
    availability_msg.data = publish_allow;

    rcl_publish(&Availability_publisher, &availability_msg, NULL);
  }
}

void servo_service(void)
{
  static float alpha, beta, gamma;
  for (int i = 0; i < 4; i++)
  {
    for (int j = 0; j < 3; j++)
    {
      if (fabsf(site_now[i][j] - site_expect[i][j]) >= fabsf(temp_speed[i][j]))
        site_now[i][j] += temp_speed[i][j];
      else
        site_now[i][j] = site_expect[i][j];
    }
    cartesian_to_polar(alpha, beta, gamma,
                       site_now[i][0], site_now[i][1], site_now[i][2]);
    polar_to_servo(i, alpha, beta, gamma);
  }
  rest_counter++;
}

unsigned long last_update = 0;
void update_servos(void)
{
  if (millis() - last_update >= 20)
  {
    last_update = millis();
    servo_service();
  }
}

void Init(const std::vector<int>& list) {
    int i = 0;

    for (int Pin : list) {

        if (i >= 16) break;

        servos[i].name = "servo" + String(i + 1);

        servos[i].pin.setPeriodHertz(50);

        servos[i].pin.attach(Pin, 500, 2400);

        servos[i].Use = servos[i].pin.attached();

        i++;
    }
}

//===========================================

void Servo_run_ROS(const void *msgin) {

    Serial.println("Message recieved");

    const std_msgs__msg__String *msg =
        (const std_msgs__msg__String *)msgin;

    // Validate received message
    if (msg == nullptr ||
        msg->data.data == nullptr ||
        msg->data.size == 0 ||
        msg->data.size >= COMMAND_BUFFER_SIZE) {
        return;
    }

    char command[COMMAND_BUFFER_SIZE];

    memcpy(
        command,
        msg->data.data,
        msg->data.size
    );

    command[msg->data.size] = '\0';

    char *input = command;

    // Ignore leading whitespace
    while (*input && isspace((unsigned char)*input)) {
        input++;
    }

    //========================================================
    // COMMAND IDENTIFICATION
    //========================================================

    // FORWARD
    // BACKWARD
    // LEFT
    // RIGHT

    // STAND
    // SIT
    
    size_t len = strlen(input);
    while (len > 0 && isspace((unsigned char)input[len - 1])) {
        input[--len] = '\0';
    }

    if (strcmp(input, "FORWARD") == 0) {
      step_forward(1);
    }
    else if (strcmp(input, "BACKWARD") == 0) {
      step_back(1);
    }
    else if (strcmp(input, "LEFT") == 0) {
      turn_left(1);
    }
    else if (strcmp(input, "RIGHT") == 0) {
      turn_right(1);
    }
    else if (strcmp(input, "STAND") == 0) {
      stand();
    }
     else if (strcmp(input, "STATUS") == 0) {
      publish_request();
    }
}

//===========================================

void check_rcl(const char *name, rcl_ret_t rc)
{
    if (rc != RCL_RET_OK)
    {
        Serial.printf(
            "[ROS] %s failed: %d\n",
            name,
            (int)rc
        );
        const rcl_error_string_t rcl_error = rcl_get_error_string();
        const rmw_error_string_t rmw_error = rmw_get_error_string();

        Serial.print("[RCL] ");
        Serial.println(rcl_error.str);

        Serial.print("[RMW] ");
        Serial.println(rmw_error.str);

        rcl_reset_error();

        Serial.println(rcl_get_error_string().str);
        rcl_reset_error();

        while (true)
            delay(1000);
    }

    Serial.printf("[ROS] %s OK\n", name);
}

void setup() {

    Serial.begin(115200);

    // Configure physical servo GPIOs
    Servo_pins = {
        18,19,23,15,16,17,32,33,14,25,26,27
    };

    Init(Servo_pins);

    set_site(0, x_default - x_offset, y_start + y_step, z_boot);
    set_site(1, x_default - x_offset, y_start + y_step, z_boot);
    set_site(2, x_default + x_offset, y_start,          z_boot);
    set_site(3, x_default + x_offset, y_start,          z_boot);

    for (int i = 0; i < 4; i++){
      for (int j = 0; j < 3; j++){
        site_now[i][j] = site_expect[i][j];
      }
    }

    // set_microros_transports(); if serial

    set_microros_wifi_transports(
        wifi_ssid,
        wifi_password,
        agent_ip,
        agent_port
    ); //if udp

    Serial.print("ESP32 IP: ");
    Serial.println(WiFi.localIP());

    allocator = rcl_get_default_allocator();

    while (rclc_support_init(&support, 0, NULL, &allocator) != RCL_RET_OK) {
        Serial.println("Waiting for micro-ROS agent...");
        delay(500);
    }

    // check_rcl(
    //   "support",
    //   rclc_support_init(
    //       &support,
    //       0,
    //       NULL,
    //       &allocator
    //   )
    // );

    rcl_init_options_t init_options = rcl_get_zero_initialized_init_options();

    check_rcl(
      "node",
      rclc_node_init_default(
          &node,
          "esp32_node",
          "",
          &support
      )
    );

    received_msg.data.data = commandBuffer;
    received_msg.data.size = 0;
    received_msg.data.capacity = COMMAND_BUFFER_SIZE;

    // Create ROS subscriber
    check_rcl(
      "subscription",
      rclc_subscription_init_default(
          &subscriber,
          &node,
          ROSIDL_GET_MSG_TYPE_SUPPORT(
              std_msgs,
              msg,
              String
          ),
          "/cmd_str" //"/servo/angle"
      )
    );

    check_rcl(
      "executor",
      rclc_executor_init(
          &executor,
          &support.context,
          1,
          &allocator
      )
    );

    check_rcl(
      "add_subscription",
      rclc_executor_add_subscription(
          &executor,
          &subscriber,
          &received_msg,
          &Servo_run_ROS,
          ON_NEW_DATA
      )
    );

    //===============================
    // PUBLISHER
    //===============================

    std_msgs__msg__Bool__init(&availability_msg);

    check_rcl(
      "availability_publisher",
      rclc_publisher_init_default(
        &Availability_publisher,
        &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(
            std_msgs,
            msg,
            Bool
        ),
        "/esp32/availability"
      )
    );
    
    availability_publisher_ready = true;

    stand();

    delay(1000);

    sit();

    delay(1000);

    stand();
}

//===========================================

void loop()
{
    rclc_executor_spin_some(
        &executor,
        RCL_MS_TO_NS(2)
    );

    delay(1);
}



//===========================================

void sit(void)
{
  publish_allow = false;
  move_speed = stand_seat_speed;
  for (int leg = 0; leg < 4; leg++) set_site(leg, KEEP, KEEP, z_boot);
  wait_all_reach();
  publish_allow = true;
}

void stand(void)
{
  publish_allow = false;
  move_speed = stand_seat_speed;
  for (int leg = 0; leg < 4; leg++) set_site(leg, KEEP, KEEP, z_default);
  wait_all_reach();
  publish_allow = true;
}

void turn_left(unsigned int step)
{
  publish_allow = false;
  move_speed = spot_turn_speed;
  while (step-- > 0)
  {
    if (site_now[3][1] == y_start)
    {
      set_site(3, x_default + x_offset, y_start, z_up); wait_all_reach();
      set_site(0, turn_x1 - x_offset, turn_y1, z_default);
      set_site(1, turn_x0 - x_offset, turn_y0, z_default);
      set_site(2, turn_x1 + x_offset, turn_y1, z_default);
      set_site(3, turn_x0 + x_offset, turn_y0, z_up); wait_all_reach();
      set_site(3, turn_x0 + x_offset, turn_y0, z_default); wait_all_reach();
      set_site(0, turn_x1 + x_offset, turn_y1, z_default);
      set_site(1, turn_x0 + x_offset, turn_y0, z_default);
      set_site(2, turn_x1 - x_offset, turn_y1, z_default);
      set_site(3, turn_x0 - x_offset, turn_y0, z_default); wait_all_reach();
      set_site(1, turn_x0 + x_offset, turn_y0, z_up); wait_all_reach();
      set_site(0, x_default + x_offset, y_start,          z_default);
      set_site(1, x_default + x_offset, y_start,          z_up);
      set_site(2, x_default - x_offset, y_start + y_step, z_default);
      set_site(3, x_default - x_offset, y_start + y_step, z_default); wait_all_reach();
      set_site(1, x_default + x_offset, y_start, z_default); wait_all_reach();
    }
    else
    {
      set_site(0, x_default + x_offset, y_start, z_up); wait_all_reach();
      set_site(0, turn_x0 + x_offset, turn_y0, z_up);
      set_site(1, turn_x1 + x_offset, turn_y1, z_default);
      set_site(2, turn_x0 - x_offset, turn_y0, z_default);
      set_site(3, turn_x1 - x_offset, turn_y1, z_default); wait_all_reach();
      set_site(0, turn_x0 + x_offset, turn_y0, z_default); wait_all_reach();
      set_site(0, turn_x0 - x_offset, turn_y0, z_default);
      set_site(1, turn_x1 - x_offset, turn_y1, z_default);
      set_site(2, turn_x0 + x_offset, turn_y0, z_default);
      set_site(3, turn_x1 + x_offset, turn_y1, z_default); wait_all_reach();
      set_site(2, turn_x0 + x_offset, turn_y0, z_up); wait_all_reach();
      set_site(0, x_default - x_offset, y_start + y_step, z_default);
      set_site(1, x_default - x_offset, y_start + y_step, z_default);
      set_site(2, x_default + x_offset, y_start,          z_up);
      set_site(3, x_default + x_offset, y_start,          z_default); wait_all_reach();
      set_site(2, x_default + x_offset, y_start, z_default); wait_all_reach();
    }
  }
  publish_allow = true;
}

void turn_right(unsigned int step)
{
  publish_allow = false;
  move_speed = spot_turn_speed;
  while (step-- > 0)
  {
    if (site_now[2][1] == y_start)
    {
      set_site(2, x_default + x_offset, y_start, z_up); wait_all_reach();
      set_site(0, turn_x0 - x_offset, turn_y0, z_default);
      set_site(1, turn_x1 - x_offset, turn_y1, z_default);
      set_site(2, turn_x0 + x_offset, turn_y0, z_up);
      set_site(3, turn_x1 + x_offset, turn_y1, z_default); wait_all_reach();
      set_site(2, turn_x0 + x_offset, turn_y0, z_default); wait_all_reach();
      set_site(0, turn_x0 + x_offset, turn_y0, z_default);
      set_site(1, turn_x1 + x_offset, turn_y1, z_default);
      set_site(2, turn_x0 - x_offset, turn_y0, z_default);
      set_site(3, turn_x1 - x_offset, turn_y1, z_default); wait_all_reach();
      set_site(0, turn_x0 + x_offset, turn_y0, z_up); wait_all_reach();
      set_site(0, x_default + x_offset, y_start,          z_up);
      set_site(1, x_default + x_offset, y_start,          z_default);
      set_site(2, x_default - x_offset, y_start + y_step, z_default);
      set_site(3, x_default - x_offset, y_start + y_step, z_default); wait_all_reach();
      set_site(0, x_default + x_offset, y_start, z_default); wait_all_reach();
    }
    else
    {
      set_site(1, x_default + x_offset, y_start, z_up); wait_all_reach();
      set_site(0, turn_x1 + x_offset, turn_y1, z_default);
      set_site(1, turn_x0 + x_offset, turn_y0, z_up);
      set_site(2, turn_x1 - x_offset, turn_y1, z_default);
      set_site(3, turn_x0 - x_offset, turn_y0, z_default); wait_all_reach();
      set_site(1, turn_x0 + x_offset, turn_y0, z_default); wait_all_reach();
      set_site(0, turn_x1 - x_offset, turn_y1, z_default);
      set_site(1, turn_x0 - x_offset, turn_y0, z_default);
      set_site(2, turn_x1 + x_offset, turn_y1, z_default);
      set_site(3, turn_x0 + x_offset, turn_y0, z_default); wait_all_reach();
      set_site(3, turn_x0 + x_offset, turn_y0, z_up); wait_all_reach();
      set_site(0, x_default - x_offset, y_start + y_step, z_default);
      set_site(1, x_default - x_offset, y_start + y_step, z_default);
      set_site(2, x_default + x_offset, y_start,          z_default);
      set_site(3, x_default + x_offset, y_start,          z_up); wait_all_reach();
      set_site(3, x_default + x_offset, y_start, z_default); wait_all_reach();
    }
  }
  publish_allow = true;
}

void step_forward(unsigned int step)
{
  publish_allow = false;
  move_speed = leg_move_speed;
  while (step-- > 0)
  {
    if (site_now[2][1] == y_start)
    {
      set_site(2, x_default + x_offset, y_start,              z_up);      wait_all_reach();
      set_site(2, x_default + x_offset, y_start + 2 * y_step, z_up);      wait_all_reach();
      set_site(2, x_default + x_offset, y_start + 2 * y_step, z_default); wait_all_reach();
      move_speed = body_move_speed;
      set_site(0, x_default + x_offset, y_start,              z_default);
      set_site(1, x_default + x_offset, y_start + 2 * y_step, z_default);
      set_site(2, x_default - x_offset, y_start + y_step,     z_default);
      set_site(3, x_default - x_offset, y_start + y_step,     z_default); wait_all_reach();
      move_speed = leg_move_speed;
      set_site(1, x_default + x_offset, y_start + 2 * y_step, z_up);      wait_all_reach();
      set_site(1, x_default + x_offset, y_start,              z_up);      wait_all_reach();
      set_site(1, x_default + x_offset, y_start,              z_default); wait_all_reach();
    }
    else
    {
      set_site(0, x_default + x_offset, y_start,              z_up);      wait_all_reach();
      set_site(0, x_default + x_offset, y_start + 2 * y_step, z_up);      wait_all_reach();
      set_site(0, x_default + x_offset, y_start + 2 * y_step, z_default); wait_all_reach();
      move_speed = body_move_speed;
      set_site(0, x_default - x_offset, y_start + y_step,     z_default);
      set_site(1, x_default - x_offset, y_start + y_step,     z_default);
      set_site(2, x_default + x_offset, y_start,              z_default);
      set_site(3, x_default + x_offset, y_start + 2 * y_step, z_default); wait_all_reach();
      move_speed = leg_move_speed;
      set_site(3, x_default + x_offset, y_start + 2 * y_step, z_up);      wait_all_reach();
      set_site(3, x_default + x_offset, y_start,              z_up);      wait_all_reach();
      set_site(3, x_default + x_offset, y_start,              z_default); wait_all_reach();
    }
  }
  publish_allow = true;
}

void step_back(unsigned int step)
{
  publish_allow = false;
  move_speed = leg_move_speed;
  while (step-- > 0)
  {
    if (site_now[3][1] == y_start)
    {
      set_site(3, x_default + x_offset, y_start,              z_up);      wait_all_reach();
      set_site(3, x_default + x_offset, y_start + 2 * y_step, z_up);      wait_all_reach();
      set_site(3, x_default + x_offset, y_start + 2 * y_step, z_default); wait_all_reach();
      move_speed = body_move_speed;
      set_site(0, x_default + x_offset, y_start + 2 * y_step, z_default);
      set_site(1, x_default + x_offset, y_start,              z_default);
      set_site(2, x_default - x_offset, y_start + y_step,     z_default);
      set_site(3, x_default - x_offset, y_start + y_step,     z_default); wait_all_reach();
      move_speed = leg_move_speed;
      set_site(0, x_default + x_offset, y_start + 2 * y_step, z_up);      wait_all_reach();
      set_site(0, x_default + x_offset, y_start,              z_up);      wait_all_reach();
      set_site(0, x_default + x_offset, y_start,              z_default); wait_all_reach();
    }
    else
    {
      set_site(1, x_default + x_offset, y_start,              z_up);      wait_all_reach();
      set_site(1, x_default + x_offset, y_start + 2 * y_step, z_up);      wait_all_reach();
      set_site(1, x_default + x_offset, y_start + 2 * y_step, z_default); wait_all_reach();
      move_speed = body_move_speed;
      set_site(0, x_default - x_offset, y_start + y_step,     z_default);
      set_site(1, x_default - x_offset, y_start + y_step,     z_default);
      set_site(2, x_default + x_offset, y_start + 2 * y_step, z_default);
      set_site(3, x_default + x_offset, y_start,              z_default); wait_all_reach();
      move_speed = leg_move_speed;
      set_site(2, x_default + x_offset, y_start + 2 * y_step, z_up);      wait_all_reach();
      set_site(2, x_default + x_offset, y_start,              z_up);      wait_all_reach();
      set_site(2, x_default + x_offset, y_start,              z_default); wait_all_reach();
    }
  }
  publish_allow = true;
}

//===========================================

void set_site(int leg, float x, float y, float z)
{
  float length_x = 0, length_y = 0, length_z = 0;
  if (x != KEEP) length_x = x - site_now[leg][0];
  if (y != KEEP) length_y = y - site_now[leg][1];
  if (z != KEEP) length_z = z - site_now[leg][2];

  float length = sqrt(pow(length_x, 2) + pow(length_y, 2) + pow(length_z, 2));

  temp_speed[leg][0] = length_x / length * move_speed * speed_multiple;
  temp_speed[leg][1] = length_y / length * move_speed * speed_multiple;
  temp_speed[leg][2] = length_z / length * move_speed * speed_multiple;

  if (x != KEEP) site_expect[leg][0] = x;
  if (y != KEEP) site_expect[leg][1] = y;
  if (z != KEEP) site_expect[leg][2] = z;
}

void wait_all_reach(void)
{
  for (int i = 0; i < 4; i++){
    while (1){
      update_servos();
      if (site_now[i][0] == site_expect[i][0]){
        if (site_now[i][1] == site_expect[i][1]){
          if (site_now[i][2] == site_expect[i][2]){
            break;
          }
        }
      }
      delay(1);
    }
  }
}

void cartesian_to_polar(volatile float &alpha, volatile float &beta, volatile float &gamma,
                        volatile float x, volatile float y, volatile float z)
{
  float v, w;
  w = (x >= 0 ? 1 : -1) * (sqrt(pow(x, 2) + pow(y, 2)));
  v = w - length_c;
  alpha = atan2(z, v) + acos((pow(length_a, 2) - pow(length_b, 2) + pow(v, 2) + pow(z, 2))
                              / 2 / length_a / sqrt(pow(v, 2) + pow(z, 2)));
  beta  = acos((pow(length_a, 2) + pow(length_b, 2) - pow(v, 2) - pow(z, 2))
               / 2 / length_a / length_b);
  gamma = (w >= 0) ? atan2(y, x) : atan2(-y, -x);
  alpha = alpha / pi * 180;
  beta  = beta  / pi * 180;
  gamma = gamma / pi * 180;
}

void polar_to_servo(int leg, float alpha, float beta, float gamma)
{
  if      (leg == 0) { alpha = 90 - alpha;             gamma += 90; }
  else if (leg == 1) { alpha += 90; beta = 180 - beta; gamma = 90 - gamma; }
  else if (leg == 2) { alpha += 90; beta = 180 - beta; gamma = 90 - gamma; }
  else if (leg == 3) { alpha = 90 - alpha;             gamma += 90; }

  int base = leg * 3;
  if (servos[base + 0].Use) servos[base + 0].pin.write(alpha + cal_servo_pin[leg][0]);
  if (servos[base + 1].Use) servos[base + 1].pin.write(beta + cal_servo_pin[leg][1]);
  if (servos[base + 2].Use) servos[base + 2].pin.write(gamma + cal_servo_pin[leg][2]);
}
