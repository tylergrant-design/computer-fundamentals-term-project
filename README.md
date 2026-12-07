# Place to store general notes and decisions

## Notes:
3 camera vision library flow diagram
```txt
camera ──OpenCV──> cv::Mat ──imwrite──> images/capture.bmp
                                              │
                                        Leptonica pixRead
                                              │
                                             Pix ──Tesseract──> text ──is_banner loop──> "B01097745"
```

## General Decisions:
* made registering students search slow O(n log n) because registration mode is use much less frequently
* attendance mode / check-in should be fast and that is O(log n) for search
* do not edt registered by hand or at least remember to add new lines