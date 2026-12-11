# AttireAnalyzer (ระบบวิเคราะห์การแต่งกาย)

A Windows desktop computer vision application built with **C++/CLI (WinForms)** and **OpenCV** that detects dominant clothing colors, outer jackets, neckties, and fabric patterns from images, videos, or a live webcam feed to classify dress code formality in real time.

---

## Features

- **Multi-Source Input:** Analyze static images (`.jpg`, `.png`, `.bmp` with full Unicode/Thai path support), looped video files (`.mp4`, `.avi`, `.mov`, `.mkv`), or live webcam streams.
- **Interactive ROI Selection:** Click and drag a Region of Interest (ROI) directly over the torso/clothing area with smooth GDI+ overlay rendering.
- **10-Category HSV Color Classification:** Identifies dominant colors using center-weighted pixel voting (3× weighting in the central 60% of the ROI to suppress background clutter):
  - **Neutral / Formal:** White (`ขาว`), Black (`ดำ`), Gray (`เทา`), Navy (`กรมท่า`)
  - **Vivid / Casual:** Blue (`ฟ้า / น้ำเงิน`), Red/Pink (`แดง / ชมพู`), Orange/Brown (`ส้ม / น้ำตาล`), Yellow (`เหลือง`), Green (`เขียว`), Purple (`ม่วง`)
- **Garment & Pattern Geometry Analysis:**
  - **Jacket Detection (`เสื้อคลุม`):** Compares outer left/right dark zones against a lighter central dress shirt region.
  - **Necktie Detection (`เนกไท`):** Measures vertical continuity along a narrow central strip flanked by light shirt fabric.
  - **Pattern Detection (`ลวดลาย`):** Computes Canny edge density within the torso core (excluding tie boundaries) to distinguish solid fabrics from prints and stripes.
- **4-Tier Dress Code Classification:**
  1. `ชุดนักศึกษา (สุภาพ)` — Student Uniform (Polite)
  2. `ชุดสุภาพ + เสื้อคลุม (สุภาพ)` — Formal Suit / Jacket (Polite)
  3. `ชุดลำลองเรียบ` — Plain Neutral Casual (Moderate)
  4. `ชุดลำลองฉูดฉาด/ลวดลาย (ไม่สุภาพ)` — Vivid or Patterned Casual (Informal)
- **Real-Time Threshold Tuning & History Log (`VisionDetailForm`):** Inspect the cropped ROI, binary HSV color mask, and Canny edge map side by side while adjusting `Saturation`, `Canny low`, and `Texture` sliders with live history updates.

---

## Architecture

The project separates native OpenCV image processing from managed .NET UI rendering to prevent `/clr` header conflicts:

| File | Layer | Responsibility |
| :--- | :--- | :--- |
| `AttireAnalyzer.h` / `.cpp` | Native C++ (`No /clr`) | Pure OpenCV (`cv::Mat`) HSV segmentation, center-weighted color voting, jacket/tie geometry checks, and Canny edge density calculation. |
| `MatBridge.h` | C++/CLI Interop | Converts native `cv::Mat` buffers into managed `System::Drawing::Bitmap^` objects. |
| `AnalysisSnapshot.h` | C++/CLI DTO | Transfers analysis results and UTF-8 Thai classification labels from `MainForm` to `VisionDetailForm`. |
| `MainForm.h` / `.cpp` | Managed WinForms | Main media viewer, GDI+ ROI mouse selection, webcam/video timer loop, and dominant color swatch display. |
| `VisionDetailForm.h` / `.cpp` | Managed WinForms | Multi-view OpenCV pipeline preview (ROI, HSV Mask, Canny Edges), interactive threshold `TrackBar` controls, and analysis history table. |

---

## Prerequisites & Setup

- **IDE:** Visual Studio 2022 (with *Desktop development with C++* and *C++/CLI support* workloads installed)
- **Library:** OpenCV 4.x (e.g., `opencv_world4120d.lib`)
- **Platform:** Windows x64

### Build Instructions
1. Clone the repository and open `AttireAnalyzer.sln` in Visual Studio.
2. Verify that **Include Directories**, **Library Directories**, and **Additional Dependencies** (`opencv_world4120d.lib` for Debug / `opencv_world4120.lib` for Release) match your local OpenCV installation path.
3. Ensure `AttireAnalyzer.cpp` has **Common Language RunTime Support** set to `No Common Language RunTime Support` and **Precompiled Header** set to `Not Using Precompiled Headers`.
4. Set the solution configuration to **Debug | x64** (or **Release | x64**), build with **`Ctrl + Shift + B`**, and run with **`F5`**.

---

## Usage

1. Launch the application and choose **เปิดภาพ (Image)**, **เปิดวิดีโอ (Video)**, or **เปิดกล้อง (Webcam)** from the right sidebar.
2. Left-click and drag a box over the torso area of the outfit (avoiding large background margins for best accuracy).
3. View the classification summary in the bottom status bar and inspect the **HSV Mask**, **Canny Edges**, and **ประวัติการวิเคราะห์** table in `VisionDetailForm`.
4. Adjust the **Saturation**, **Canny low**, or **Texture** sliders to fine-tune sensitivity under different lighting conditions.
