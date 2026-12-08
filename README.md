# Place to store general notes and decisions

## General Decisions:
* made registering students search slow O(n log n) because registration mode is use much less frequently
* attendance mode / check-in should be fast and that is O(log n) for search
* do not edt registered by hand or at least remember to add new lines

## Data Files:
| File | Format |
| --- | --- |
| `data/class_list.csv` | Tab-separated, in the order: banner, first, last |
| `data/registered.csv` | Comma-separated, in the order: first, last, banner, barcode |
| `data/Attendance_YYYY-MM-DD.txt` | `banner, first last, YYYY-MM-DD HH:MM:SS` |

## Build and Run:
One-time set-up:
1. Install the libraries in `requirements.txt`
2. Set path variables
3. Compile:
```
clang++ -std=c++17 -Wall -Wextra *.cpp -IC:\msys64\clangarm64\include\opencv5 -lopencv_core -lopencv_videoio -lopencv_imgproc -lopencv_imgcodecs -ltesseract -lleptonica -o attendance.exe
```
4. Run:
```
.\attendance.exe
```
