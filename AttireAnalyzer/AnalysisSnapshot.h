// AnalysisSnapshot.h - managed DTO ที่ส่งจาก Form 1 -> Form 2 (Form 2 ไม่แตะ cv::Mat เลย)
#pragma once
#include "AttireAnalyzer.h"
#include "MatBridge.h"

public ref class AnalysisSnapshot {
public:
    Bitmap^ Roi;        // ภาพ ROI
    Bitmap^ Mask;       // binary mask สีหลัก
    Bitmap^ Edges;      // Canny edge
    String^ ColorName;
    String^ OutfitName;
    Color   DominantColor;
    bool    HasJacket, HasTie, HasPattern;
    int     PoliteLevel;
    double  EdgeDensity;

    static AnalysisSnapshot^ From(const AttireResult& r)
    {
        AnalysisSnapshot^ s = gcnew AnalysisSnapshot();
        s->Roi = MatBridge::ToBitmap(r.roi);
        s->Mask = MatBridge::ToBitmap(r.mask);
        s->Edges = MatBridge::ToBitmap(r.edges);
        s->DominantColor = Color::FromArgb((int)r.dominantBGR[2], (int)r.dominantBGR[1], (int)r.dominantBGR[0]);
        s->HasJacket = r.hasJacket; s->HasTie = r.hasTie; s->HasPattern = r.hasPattern;
        s->PoliteLevel = r.politeLevel; s->EdgeDensity = r.edgeDensity;

        switch (r.dominant) {
        case CC_WHITE:  s->ColorName = L"\u0E02\u0E32\u0E27"; break;                                       // ขาว
        case CC_BLACK:  s->ColorName = L"\u0E14\u0E33"; break;                                             // ดำ
        case CC_GRAY:   s->ColorName = L"\u0E40\u0E17\u0E32"; break;                                       // เทา
        case CC_NAVY:   s->ColorName = L"\u0E01\u0E23\u0E21\u0E17\u0E48\u0E32"; break;                     // กรมท่า
        case CC_BLUE:   s->ColorName = L"\u0E1F\u0E49\u0E32 / \u0E19\u0E49\u0E33\u0E40\u0E07\u0E34\u0E19"; break; // ฟ้า / น้ำเงิน
        case CC_RED:    s->ColorName = L"\u0E41\u0E14\u0E07 / \u0E0A\u0E21\u0E1E\u0E39"; break;            // แดง / ชมพู
        case CC_ORANGE: s->ColorName = L"\u0E2A\u0E49\u0E21 / \u0E19\u0E49\u0E33\u0E15\u0E32\u0E25"; break;// ส้ม / น้ำตาล
        case CC_YELLOW: s->ColorName = L"\u0E40\u0E2B\u0E25\u0E37\u0E2D\u0E07"; break;                     // เหลือง
        case CC_GREEN:  s->ColorName = L"\u0E40\u0E02\u0E35\u0E22\u0E27"; break;                           // เขียว
        case CC_PURPLE: s->ColorName = L"\u0E21\u0E48\u0E27\u0E07"; break;                                 // ม่วง
        default:        s->ColorName = L"\u0E44\u0E21\u0E48\u0E23\u0E30\u0E1A\u0E38"; break;               // ไม่ระบุ
        }

        switch (r.outfit) {
        case OT_STUDENT_UNIFORM:
            s->OutfitName = L"\u0E0A\u0E38\u0E14\u0E19\u0E31\u0E01\u0E28\u0E36\u0E01\u0E29\u0E32 (\u0E2A\u0E38\u0E20\u0E32\u0E1E)"; // ชุดนักศึกษา (สุภาพ)
            break;
        case OT_FORMAL_JACKET:
            s->OutfitName = L"\u0E0A\u0E38\u0E14\u0E2A\u0E38\u0E20\u0E32\u0E1E + \u0E40\u0E2A\u0E37\u0E49\u0E2D\u0E04\u0E25\u0E38\u0E21 (\u0E2A\u0E38\u0E20\u0E32\u0E1E)"; // ชุดสุภาพ + เสื้อคลุม (สุภาพ)
            break;
        case OT_PLAIN_CASUAL:
            s->OutfitName = L"\u0E0A\u0E38\u0E14\u0E25\u0E33\u0E25\u0E2D\u0E07\u0E40\u0E23\u0E35\u0E22\u0E1A"; // ชุดลำลองเรียบ
            break;
        default:
            s->OutfitName = L"\u0E0A\u0E38\u0E14\u0E25\u0E33\u0E25\u0E2D\u0E07\u0E09\u0E39\u0E14\u0E09\u0E32\u0E14/\u0E25\u0E27\u0E14\u0E25\u0E32\u0E22 (\u0E44\u0E21\u0E48\u0E2A\u0E38\u0E20\u0E32\u0E1E)"; // ชุดลำลองฉูดฉาด/ลวดลาย (ไม่สุภาพ)
            break;
        }
        return s;
    }
};