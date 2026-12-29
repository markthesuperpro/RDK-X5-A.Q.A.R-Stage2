# STEP 1: Import Basic Dependencies
from cv2 import namedWindow, WINDOW_AUTOSIZE, imshow, waitKey, destroyAllWindows, setUseOptimized, setNumThreads, flip
from json import dumps
from os import environ
from urllib.request import Request, urlopen

# STEP 2: Import RCLPY
from rclpy import init, shutdown
from rclpy.node import Node
from std_msgs.msg import Bool
from sys import stdout

# STEP 2: Import Yolo Pose Wrapper
from ultralytics_yolo_pose import UltralyticsYOLOPose, UltralyticsYOLOPoseConfig
from supervision import EdgeAnnotator, VertexAnnotator, KeyPoints
from threaded_videocapture import ThreadedVideoCapture

# STEP 3: Model Path and Configure
model_path = "/home/sunrise/.cache/rdk-models/yolov8m_pose_bayese_640x640_nv12.bin"
config = UltralyticsYOLOPoseConfig(
    model_path=model_path,
    classes_num=1,
    score_thres=0.25,
    nms_thres=0.70,
    reg=16,
    nkpt=17,
    resize_type=1,
)
pose = UltralyticsYOLOPose(config)

# STEP 4: Configure BPU Scheduler
pose.set_scheduling_params(
    priority=255,
    bpu_cores=[0]
) 

# STEP 5: Image Url and Cv2 Window
URL = 'http://192.168.1.36:8080/?action=stream'
winName = 'ESP32s3-Wroom1 CAMERA'
setNumThreads(4)
setUseOptimized(True)
namedWindow(winName,WINDOW_AUTOSIZE)

init()
stdout.reconfigure(write_through=True)

m = Bool()
n = Node(
    'AI_Node',
    enable_rosout=False,
    start_parameter_services=False)
publisher = n.create_publisher(
    Bool,
    '/esp32/availability',
    1
)

# STEP 6: Configure Annotator
edge_anno = EdgeAnnotator(thickness=2)
point_anno = VertexAnnotator(radius=3)
KPT_CONF_THRES = 0.50

detection_count = 0
PRIORITY = "LOW"
i = 0

data = dumps({"to": "U1f4eece9f71da8436edc9305cfcf8baf", "messages": [{"type": "text", "text": "Urgent! ALERT! A Person Was Detected Fallen Down!"}]}).encode() #replace markthepro7777 with your line personal id

with ThreadedVideoCapture(URL,frame_queue_size=1,timeout=None) as stream:
    while True:

        # STEP 7: Read with Threaded Capture
        N, img = stream.read()

        if N and img is not None and img.size > 0:
            img = flip(img, -1)

            # STEP 8: Run Inference
            _, _, kpts = pose.predict(img)

            # STEP 9: Plot "Landmarks"
            if kpts.shape[0]:
                for person in kpts: #Each Person
                    poses = person[:,:2] #Select all Keypoints (:2)
                    confidences = person[:,2] #Confidence Score #Index 2 since its [person-0,poses-1,confidence-2]

                    left_d = abs(poses[5][1]-poses[11][1])
                    right_d = abs(poses[6][1]-poses[12][1])
                    print("left:",left_d)
                    print("right:",right_d)

                    if confidences[5] > 0.3 and confidences[6] > 0.3 and confidences[11] > 0.3 and confidences[12] > 0.3:
                        if min(left_d,right_d) < 15: 
                            print("confidences 5:"+str(confidences[5]))
                            print("confidences 6:"+str(confidences[6]))
                            print("detected")
                            detection_count += 1
                            i += 1
                            m.data = False
                            publisher.publish(m)
                        else: 
                            i = 0
                            m.data = True
                            publisher.publish(m)
                            detection_count = 0                        
            
                keypoints = KeyPoints(xy=kpts[:, :, :2],keypoint_confidence=kpts[:, :, 2],visible=kpts[:, :, 2] >= KPT_CONF_THRES)
                img = edge_anno.annotate(img, keypoints)
                img = point_anno.annotate(img, keypoints)

            # STEP 10: Display IMG
            imshow(winName, img)

        if detection_count <= 15:
            PRIORITY = "LOW"
        elif detection_count <= 45:
            PRIORITY = "MEDIUM"
        elif detection_count > 45:
            PRIORITY = "HIGH"
        print(PRIORITY)
        print(i)

        if i == 301:
            i = 4

        if PRIORITY == "HIGH" and ( i == 3 or i == 300 ):
            req = Request("https://api.line.me/v2/bot/message/push", data=data, headers={
                "Authorization": f"Bearer {environ['LINE_CHANNEL_ACCESS_TOKEN']}",
                "Content-Type": "application/json"
            })
            with urlopen(req) as resp:
                print("LINE API Status:", resp.status)

        if (waitKey(5) & 0xFF) == 27:
            break

destroyAllWindows()
shutdown()