import cv2
import numpy as np

def detect_color(color, frame):
    if color == 'red':
        lower = np.array([0, 70, 50])
        upper = np.array([10, 255, 255])
    elif color == 'green':
        lower = np.array([35, 75, 75])
        upper = np.array([75, 255, 255])
        
    hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)
    mask = cv2.inRange(hsv, lower, upper)
    
    mask = cv2.erode(mask, None, iterations=2)
    mask = cv2.dilate(mask, None, iterations=2)
    
    return mask
        
cap = cv2.VideoCapture(0)

while True:
    
    ret, frame = cap.read()
    
    red_mask = detect_color('red', frame)
    green_mask = detect_color('green', frame)
    
    cv2.imshow('red', red_mask)
    cv2.imshow('green', green_mask)
    
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()
