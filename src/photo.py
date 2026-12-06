import cv2

def capture_photo(camera_index):
    cap = cv2.VideoCapture(camera_index, cv2.CAP_V4L2)
    if not cap.isOpened():
        print("cannot open")
        return
    
    ret, frame = cap.read()

    if not ret:
        print("cannot read")
        return


    cv2.imwrite('photo.jpg', frame)

    cap.release()

capture_photo(15)
