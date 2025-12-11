\# Camera B\&W App



A simple desktop application built with \*\*Qt 6\*\* that allows users to view their camera feed in real-time, toggle \*\*Black \& White mode\*\*, and capture photos.  



---



\## Features



\- \*\*Live Camera Feed\*\*: Displays the video stream from your default camera.

\- \*\*Black \& White Mode\*\*: Toggle between color and grayscale video feed.

\- \*\*Capture Photos\*\*: Take pictures from the live feed and save them as `.png` or `.jpg`.

\- \*\*Simple \& Intuitive UI\*\*: Minimalist design using `QLabel`, `QPushButton`, and `QCheckBox`.



---



\## Screenshots



!\[Camera Feed Screenshot](screenshot.png)  

\*Example of live camera feed in Black \& White mode.\*



---



\## Requirements



\- \*\*Qt 6\*\* (Tested on Qt 6.5+)

\- C++17 compatible compiler (MSVC, GCC, or Clang)

\- Operating System: Windows/Linux/macOS (with a functional camera)



---



\## Installation



1\. \*\*Clone the repository\*\*  

&nbsp;  ```bash

&nbsp;  git clone https://github.com/yourusername/CameraBWApp.git

&nbsp;  cd CameraBWApp

Open in Qt Creator

Open the .pro or CMake project file in Qt Creator.



Build and Run



Select your desktop kit (e.g., Desktop Qt 6.5 MinGW or MSVC)



Build and run the project



Usage

Launch the application.



If a camera is detected, the live feed will display.



Toggle Black \& White Mode using the checkbox.



Click Take Picture to capture and save the current frame.



Code Overview

main.cpp: Main application logic including UI setup, camera initialization, and frame processing.



Grayscale Conversion:

The function toGrayscale(const QImage \&img) converts color frames to grayscale using QImage::Format\_Grayscale8.



Media Handling:

Utilizes QCamera, QMediaCaptureSession, QVideoSink, and QImageCapture.



Notes

The app automatically detects the default video input device. If no camera is available, a warning message is displayed.



Captured images are saved in the format selected in the file dialog (.png or .jpg).



The application scales the video feed to fit the display area while maintaining the aspect ratio.



Contributing

Contributions are welcome! You can:



Add support for multiple cameras



Improve performance for high-resolution cameras



Add filters or image effects



Please fork the repository and submit a pull request.



License

This project is licensed under the MIT License. See the LICENSE file for details.





