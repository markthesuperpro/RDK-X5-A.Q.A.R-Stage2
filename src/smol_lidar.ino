// Include Basic Libraries
//===============================================
#include <Arduino.h>
#include <WiFi.h>
extern "C" {
    #include <LIDAR_CC.h>
}

// Include ROS Libraries
//===============================================
#include <micro_ros_arduino.h>
#include <rcl/rcl.h>
#include <rclc/rclc.h>
#include <sensor_msgs/msg/laser_scan.h>
#include <rosidl_runtime_c/string_functions.h>

// CONFIGURATION
//===============================================
#define LIDAR_MIN_MM         30
#define LIDAR_MAX_MM         12000

#define LIDAR_RATE_HZ        10.0f

#define PI_F                 3.14159265358979323846f
#define TWO_PI_F             6.28318530717958647692f

// Define LIDAR classes
//===============================================
static ESPLIDAR_Class_t lidar;
static const LIDAR_Ops_t* lidarOps;

// Define ROS node, publisher, supporter, allocator and Topic Type
//===============================================
rcl_node_t node;
rcl_publisher_t publisher;
rclc_support_t support;
rcl_allocator_t allocator;
sensor_msgs__msg__LaserScan lidar_msg;

// Define Buffer and Ranges
//===============================================
static uint8_t rxBuffer[256];
static float ranges[LIDAR_POINT_MAX];

// Set Wifi and Agent Credentials
//===============================================
char wifi_ssid[] = "****";
char wifi_password[] = "****";

char agent_ip[] = "192.168.1.**";
const uint32_t agent_port = ****;

// Function for Mapping Angles
//===============================================
uint16_t Map_Angle(uint16_t Angle) {
  return (180 - Angle + 360) % 360;
}

// Function for Converting Scanned points
//===============================================
static void convertScan(const LIDAR_Scan_t *scan)
{
    for (uint16_t i = 0; i < LIDAR_POINT_MAX; i++){
        const uint16_t src = Map_Angle(i);
        const uint16_t mm = scan->Distance_Mm[src];

        ranges[i] =
            (mm < LIDAR_MIN_MM || mm > LIDAR_MAX_MM)
            ? INFINITY
            : (float)mm * 0.001f;
    }
}

void setup()
{
    //Serial.begin(115200);

    // Initialize Serial0
    //===============================================
    //Serial0.setRxBufferSize(2048);
    //Serial0.begin(230400, SERIAL_8N1, 20, 21);
    //Serial0.begin(230400, SERIAL_8N1, 1, 3);
    Serial2.setRxBufferSize(2048);
    Serial2.begin(230400, SERIAL_8N1, 16, 17);

    // Set Lidar Type
    //===============================================
    ESPLIDAR_Init(&lidar, "MS200");
    lidarOps = lidar.base.ops;

    // Initialize Wifi transports and set Tx Power
    //===============================================
    // WiFi.onEvent([](WiFiEvent_t event, WiFiEventInfo_t info) {
    //   WiFi.setTxPower(WIFI_POWER_8_5dBm);
    // }, ARDUINO_EVENT_WIFI_STA_START);                           //ESP32-C3 only
    set_microros_wifi_transports(
        wifi_ssid,
        wifi_password,
        agent_ip,
        agent_port
    );

    // Initialize Allocator
    //===============================================
    allocator = rcl_get_default_allocator();
    rclc_support_init(&support, 0, NULL, &allocator);

    // Initialize Node
    //===============================================
    rclc_node_init_default(
      &node,
      "esp_scan",
      "",
      &support
    );

    // Initialize Message types
    //===============================================
    sensor_msgs__msg__LaserScan__init(&lidar_msg);

    rosidl_runtime_c__String__assign(&lidar_msg.header.frame_id,"laser_frame");

    // Initialize Angles
    //===============================================
    lidar_msg.angle_min = -PI_F;
    lidar_msg.angle_increment = TWO_PI_F / LIDAR_POINT_MAX;
    lidar_msg.angle_max = lidar_msg.angle_min + (LIDAR_POINT_MAX - 1)*lidar_msg.angle_increment;

    // Initialize Timestamp and range
    //===============================================
    lidar_msg.time_increment = 0.0f;
    lidar_msg.scan_time = 1.0f / LIDAR_RATE_HZ;
    lidar_msg.range_min =LIDAR_MIN_MM * 0.001f;
    lidar_msg.range_max = LIDAR_MAX_MM * 0.001f;

    lidar_msg.ranges.data = ranges;
    lidar_msg.ranges.size = LIDAR_POINT_MAX;
    lidar_msg.ranges.capacity = LIDAR_POINT_MAX;

    for (uint16_t i = 0; i < LIDAR_POINT_MAX; i++){
        ranges[i] = INFINITY;
    }

    // Initialize Publisher
    //===============================================
    rclc_publisher_init_default(
      &publisher,
      &node,
      ROSIDL_GET_MSG_TYPE_SUPPORT(
          sensor_msgs,
          msg,
          LaserScan
      ),
      "/scan"
    );

    rmw_uros_sync_session(1000);

}

void loop()
{
  // Read Serial
  //===============================================
  //size_t count = Serial0.read(rxBuffer,sizeof(rxBuffer));
  size_t count = Serial2.read(rxBuffer,sizeof(rxBuffer));
  
  // Set Recieve Bytes
   //===============================================
  for (size_t i = 0; i < count; i++){
    lidarOps->LIDAR_RECEIVE_BYTE(&lidar.base,rxBuffer[i]);
  }

  // Check New Scan
  //===============================================
  if (lidarOps->LIDAR_HAS_NEW_SCAN(&lidar.base)) {

    // Get Scan and COnvert Scan
    //===============================================
    const LIDAR_Scan_t *scan = &lidar.scan[lidar.ready_index];
    convertScan(scan);

    // Clear Scan
    //===============================================
    lidarOps->LIDAR_CLEAR_NEW_SCAN(&lidar.base);

    // Publish Lidar
    //===============================================
    const rcl_ret_t ret =
        rcl_publish(
            &publisher,
            &lidar_msg,
            nullptr
        );
  }
}
