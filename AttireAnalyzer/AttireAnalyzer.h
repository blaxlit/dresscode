// AttireAnalyzer.h - native C++ ล้วน (ห้ามมี System:: / ^ ในไฟล์นี้)
#pragma once
#include <opencv2/core/core.hpp>
#include <opencv2/imgproc/imgproc.hpp>

enum ColorClass {
    CC_WHITE,
    CC_BLACK,
    CC_GRAY,
    CC_NAVY,
    CC_BLUE,
    CC_RED,
    CC_ORANGE,
    CC_YELLOW,
    CC_GREEN,
    CC_PURPLE,
    CC_COUNT
};

enum OutfitType { OT_STUDENT_UNIFORM, OT_FORMAL_JACKET, OT_PLAIN_CASUAL, OT_FLASHY_CASUAL };

// ค่าที่ TrackBar ใน Form 2 ปรับ
struct AttireParams {
    int    satThresh = 45;    // S <= ค่านี้ = สีไร้สี (ขาว/เทา/ดำ)
    int    darkV = 95;    // V < ค่านี้ = มืด (ดำ/สูทเข้ม)
    int    brightV = 165;   // V >= ค่านี้ = สว่าง (ขาว/เชิ้ตอ่อน)
    int    cannyLow = 60;    // Canny high = low * 3
    double textureThresh = 0.09;  // edge density เกินนี้ = มีลวดลาย
};

struct AttireResult {
    bool        valid = false;
    ColorClass  dominant = CC_GRAY;
    float       ratio[CC_COUNT] = { 0 };
    cv::Scalar  dominantBGR;                 // สีเฉลี่ยของ pixel กลุ่มสีหลัก (ไว้ทำแถบสี)
    bool        hasJacket = false, hasTie = false, hasPattern = false;
    double      edgeDensity = 0;
    OutfitType  outfit = OT_PLAIN_CASUAL;
    int         politeLevel = 1;             // 2 = สุภาพ, 1 = ปานกลาง, 0 = ไม่สุภาพ
    cv::Mat     roi, mask, edges;            // clone ทั้งหมด ปลอดภัยต่อการแก้ภาพต้นฉบับ
};

namespace AttireAnalyzer {
    AttireResult Analyze(const cv::Mat& roiBGR, const AttireParams& p);
}