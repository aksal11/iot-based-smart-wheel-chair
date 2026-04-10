import cv2
import dlib
import serial
import time
from scipy.spatial import distance

# Serial connection (change COM port)
ser = serial.Serial('COM3', 9600)
time.sleep(2)

# Load models
detector = dlib.get_frontal_face_detector()
predictor = dlib.shape_predictor("shape_predictor_68_face_landmarks.dat")

# Eye landmark indices
LEFT_EYE = list(range(36, 42))
RIGHT_EYE = list(range(42, 48))

def EAR(eye):
    A = distance.euclidean(eye[1], eye[5])
    B = distance.euclidean(eye[2], eye[4])
    C = distance.euclidean(eye[0], eye[3])
    return (A + B) / (2.0 * C)

cap = cv2.VideoCapture(0)

BLINK_THRESHOLD = 0.25
blink_frames = 0
blink_count = 0

last_blink_time = time.time()
command_sent = False

while True:
    ret, frame = cap.read()
    if not ret:
        break

    gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
    faces = detector(gray)

    for face in faces:
        landmarks = predictor(gray, face)

        leftEye = [(landmarks.part(n).x, landmarks.part(n).y) for n in LEFT_EYE]
        rightEye = [(landmarks.part(n).x, landmarks.part(n).y) for n in RIGHT_EYE]

        ear = (EAR(leftEye) + EAR(rightEye)) / 2.0

        # Detect blink
        if ear < BLINK_THRESHOLD:
            blink_frames += 1
        else:
            if blink_frames >= 2:
                blink_count += 1
                print(f"Blink #{blink_count}")
                last_blink_time = time.time()
                command_sent = False
            blink_frames = 0

    # After small pause → decide action
    if blink_count > 0 and (time.time() - last_blink_time) > 1.5 and not command_sent:

        if blink_count == 1:
            print("➡ FORWARD")
            ser.write(b'F')

        elif blink_count == 2:
            print("⬅ BACKWARD")
            ser.write(b'B')

        elif blink_count == 3:
            print("↩ LEFT")
            ser.write(b'L')

        elif blink_count == 4:
            print("↪ RIGHT")
            ser.write(b'R')

        else:
            print("Ignored (too many blinks)")

        blink_count = 0
        command_sent = True

    # STOP condition (no blink for 5 sec)
    if (time.time() - last_blink_time) >= 5 and not command_sent:
        print("⛔ STOP (No blink)")
        ser.write(b'S')
        command_sent = True

    cv2.imshow("Blink Control", frame)

    if cv2.waitKey(1) & 0xFF == 27:
        break

cap.release()
cv2.destroyAllWindows()

# for adjustments
# BLINK_THRESHOLD = 0.25   # try 0.20–0.30
# blink_frames >= 2        # sensitivity
# 1.5 seconds delay        # grouping blinks
# 5 seconds stop time      # already correct