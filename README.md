# OCR_Client_GUI

A simple Qt-based desktop application that sends images to an OCR server and displays the extracted text.

The application is designed to work together with the OCR Server built using C++, OpenCV, and Tesseract (Repository: OCR_Server).

------------------------------------------------------------

## FEATURES

- Graphical interface for easy image selection
- Supports multiple OCR languages (German, English)
- Sends images directly to a local OCR server
- Displays extracted text
- Built with Qt Widgets

------------------------------------------------------------

## USAGE

1. Start the OCR Server
   Server runs on:
   http://127.0.0.1:8080

2. Start the GUI Application

3. Extract text from an image

   - Click "Open" to select an image file
   - Choose OCR language (deu / eng)
   - Click "Extract Text"
   - The recognized text is shown in the output field

------------------------------------------------------------

## HOW IT WORKS

- The image is loaded from disk
- It is sent as raw binary data via HTTP POST
- Language is passed via X-Language header
- The server performs OCR using Tesseract
- Result is returned and displayed in the GUI

------------------------------------------------------------

## REQUIREMENTS

- Qt Integration for Visual Studio
- C++17 or higher
- OCR Server running locally

------------------------------------------------------------

## NOTES

- OCR is fully performed on the server
- GUI only handles input/output
- Server must be running before using the client
