# AttireAnalyzer (ระบบวิเคราะห์การแต่งกาย)

A Windows desktop computer vision application built with **C++/CLI (WinForms)** and **OpenCV** that detects dominant clothing colors, outer jackets, neckties, and fabric patterns from still images or a live webcam feed to classify dress code formality in real time.

---

## Demo

<!-- Add screenshots / demo video here, e.g.:
![MainForm](docs/mainform.png)
![VisionDetailForm](docs/detailform.png)
Demo video: <link>
-->

---

## Features

- **Input Sources:** Analyze static images (`.jpg`, `.jpeg`, `.png`, `.bmp` with full Unicode/Thai path support) or a live webcam stream.
- **Interactive ROI Selection:** Click and drag a Region of Interest (ROI) directly over the torso/clothing area with GDI+ overlay rendering. The box is clamped to the image bounds, and a selection smaller than 9 px is ignored.
- **10-Category HSV Color Classification:** Identifies dominant colors using center-weighted pixel voting (3× weighting in the central 60% of the ROI to suppress background clutter):
  - **Neutral / Formal:** White (`ขาว`), Black (`ดำ`), Gray (`เทา`), Navy (`กรมท่า`)
  - **Vivid / Casual:** Blue (`ฟ้า / น้ำเงิน`), Red/Pink (`แดง / ชมพู`), Orange/Brown (`ส้ม / น้ำตาล`), Yellow (`เหลือง`), Green (`เขียว`), Purple (`ม่วง`)
- **Garment & Pattern Geometry Analysis:**
  - **Jacket Detection (`เสื้อคลุม`):** Compares outer left/right dark zones against a lighter central dress shirt region.
  - **Necktie Detection (`เนกไท`):** Measures vertical continuity along a narrow central strip flanked by light shirt fabric. The result is shown in the UI and history table; it is not used in the final classification.
  - **Pattern Detection (`ลวดลาย`):** Computes Canny edge density within the torso core (excluding tie boundaries) to distinguish solid fabrics from prints and stripes.
- **4-Tier Dress Code Classification:**
  1. `ชุดนักศึกษา (สุภาพ)` — Student Uniform (Polite)
  2. `ชุดสุภาพ + เสื้อคลุม (สุภาพ)` — Formal Suit / Jacket (Polite)
  3. `ชุดลำลองเรียบ` — Plain Neutral Casual (Moderate)
  4. `ชุดลำลองฉูดฉาด/ลวดลาย (ไม่สุภาพ)` — Vivid or Patterned Casual (Informal)
- **Real-Time Threshold Tuning & History Log (`VisionDetailForm`):** Inspect the cropped ROI, binary HSV color mask, and Canny edge map side by side while adjusting `Saturation`, `Canny low`, and `Texture` sliders (defaults 45 / 60 / 0.090) with live history updates.

---

## Architecture

The project separates native OpenCV image processing from managed .NET UI rendering to prevent `/clr` header conflicts:

| File | Layer | Responsibility |
| :--- | :--- | :--- |
| `AttireAnalyzer.h` / `.cpp` | Native C++ (`No /clr`) | Pure OpenCV (`cv::Mat`) HSV segmentation, center-weighted color voting, jacket/tie geometry checks, and Canny edge density calculation. |
| `MatBridge.h` | C++/CLI Interop | Converts native `cv::Mat` buffers into managed `System::Drawing::Bitmap^` objects. |
| `AnalysisSnapshot.h` | C++/CLI DTO | Transfers analysis results, bitmaps, and Thai classification labels from `MainForm` to `VisionDetailForm`. |
| `MainForm.h` / `.cpp` | Managed WinForms | Image/webcam viewer, GDI+ ROI mouse selection, webcam timer loop, and dominant color swatch display. |
| `VisionDetailForm.h` / `.cpp` | Managed WinForms | Multi-view OpenCV pipeline preview (ROI, HSV Mask, Canny Edges), interactive threshold `TrackBar` controls, and analysis history table. |

Data flow: `MainForm` (image/webcam + ROI) → `AttireAnalyzer` → `AnalysisSnapshot` → `VisionDetailForm`. When a slider moves, `VisionDetailForm` raises `ParamsChanged` and `MainForm` re-analyzes the current ROI.

---

## Prerequisites & Setup

- **IDE:** Visual Studio with the *Desktop development with C++* workload and *C++/CLI support* installed. The project file uses platform toolset `v145`; if your Visual Studio does not have it, retarget the solution (for example `v143` for Visual Studio 2022).
- **Framework:** .NET Framework 4.7.2
- **Library:** OpenCV (the project links `opencv_world510d.lib` for Debug and `opencv_world510.lib` for Release)
- **Platform:** Windows x64

### Build Instructions
1. Clone the repository and open `AttireAnalyzer.slnx` in Visual Studio.
2. Update **Include Directories** (`...\opencv\build\include`), **Library Directories** (`...\opencv\build\x64\vc16\lib`), and **Additional Dependencies** to match your local OpenCV installation. The committed project points to `D:\opencv\opencv\build\...`.
3. Ensure `AttireAnalyzer.cpp` has **Common Language RunTime Support** set to `No Common Language RunTime Support` and **Precompiled Header** set to `Not Using Precompiled Headers`.
4. Set the solution configuration to **Debug | x64** (or **Release | x64**), build with **`Ctrl + Shift + B`**, and run with **`F5`**.
5. Make sure the OpenCV `bin` folder (containing `opencv_world510.dll`) is on `PATH`, or copy the DLL next to the built `.exe`.

---

## Usage

1. Launch the application and choose **เปิดภาพ (Image)** or **เปิดกล้อง (Webcam)** from the right sidebar.
2. Left-click and drag a box over the torso area of the outfit (avoiding large background margins for best accuracy).
3. Read the classification summary in the result label, then inspect the **HSV Mask**, **Canny Edges**, and **ประวัติการวิเคราะห์** table in `VisionDetailForm` (open it again with **หน้าต่างปรับค่า / ประวัติ**).
4. Adjust the **Saturation**, **Canny low**, or **Texture** sliders to fine-tune sensitivity under different lighting conditions.
5. Use **ล้างกรอบ ROI** to clear the selection and draw a new one.

---

## Known Limitations

- Light blue or pink shirts can be counted as vivid colors and classified as casual.
- Skin visible inside the ROI (neck, hands) mixes into the color vote.
- A plain white shirt is classified as a student uniform because collars are not checked.
- Lighting changes may require re-tuning the sliders.
