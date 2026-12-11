// AttireAnalyzer.cpp - คลิกขวาไฟล์นี้ > Properties > C/C++ > General >
//   Common Language RunTime Support = No   (+ Precompiled Header = Not Using)
#include "AttireAnalyzer.h"
#include <algorithm>
using namespace cv;

static double ratioOf(const Mat& m) {
    return m.empty() ? 0.0 : (double)countNonZero(m) / (double)m.total();
}

// ให้น้ำหนักโซนกลาง 60% ของกรอบ ROI มากกว่าขอบภาพ 3 เท่า เพื่อลดผลกระทบจากพื้นหลังด้านข้าง
static double weightedRatioOf(const Mat& m) {
    if (m.empty()) return 0.0;
    int W = m.cols, H = m.rows;
    Rect core(W / 5, H / 5, std::max(1, W * 3 / 5), std::max(1, H * 3 / 5));
    double totalNz = (double)countNonZero(m);
    double coreNz = (double)countNonZero(m(core));
    double weightedSum = totalNz + 2.0 * coreNz;
    double maxWeighted = (double)m.total() + 2.0 * core.area();
    return weightedSum / std::max(1.0, maxWeighted);
}

AttireResult AttireAnalyzer::Analyze(const Mat& roiBGR, const AttireParams& p)
{
    AttireResult r;
    if (roiBGR.empty() || roiBGR.type() != CV_8UC3 || roiBGR.cols < 9 || roiBGR.rows < 9)
        return r;                                   // valid = false
    r.roi = roiBGR.clone();
    const int W = r.roi.cols, H = r.roi.rows;

    // ---------- 1) สีหลัก (HSV 10 เฉดสี + ถ่วงน้ำหนักกลางภาพ) ----------
    Mat hsv;
    cvtColor(r.roi, hsv, COLOR_BGR2HSV);

    // กรมท่า (Navy): ต้องมีความอิ่มตัวสีน้ำเงินชัดเจน (S >= satThresh + 5, V: 35..160) เพื่อไม่ให้แย่งสีดำ/เทาเข้ม
    int navyMinS = std::max(p.satThresh + 5, 50);
    Mat lowSat, hiSat, vBright, vDark, navy;
    inRange(hsv, Scalar(0, 0, 0), Scalar(179, p.satThresh, 255), lowSat);
    inRange(hsv, Scalar(0, p.satThresh + 1, 0), Scalar(179, 255, 255), hiSat);
    inRange(hsv, Scalar(0, 0, p.brightV), Scalar(179, 255, 255), vBright);
    inRange(hsv, Scalar(0, 0, 0), Scalar(179, 255, p.darkV - 1), vDark);
    inRange(hsv, Scalar(100, navyMinS, 35), Scalar(132, 255, 160), navy);

    Mat notNavy, notDark, notBright, white, black, gray, vividBase, tmp;
    bitwise_not(navy, notNavy);
    bitwise_not(vDark, notDark);
    bitwise_not(vBright, notBright);

    bitwise_and(lowSat, vBright, white);                          // 0: ขาว
    bitwise_and(vDark, notNavy, black);                           // 1: ดำ (รวมเทาเข้ม/ดำสนิทที่ไม่ใช่กรมท่า)
    bitwise_and(lowSat, notBright, tmp);
    bitwise_and(tmp, notDark, tmp);
    bitwise_and(tmp, notNavy, gray);                              // 2: เทา

    // ฐานสีสด (อิ่มตัว + ไม่มืด + ไม่ใช่กรมท่า)
    bitwise_and(hiSat, notDark, tmp);
    bitwise_and(tmp, notNavy, vividBase);

    Mat hBlue, hRed1, hRed2, hRed, hOrange, hYellow, hGreen, hPurple;
    Mat blueMask, redMask, orangeMask, yellowMask, greenMask, purpleMask;

    inRange(hsv, Scalar(86, 0, 0), Scalar(135, 255, 255), hBlue);
    inRange(hsv, Scalar(0, 0, 0), Scalar(10, 255, 255), hRed1);
    inRange(hsv, Scalar(165, 0, 0), Scalar(179, 255, 255), hRed2);
    bitwise_or(hRed1, hRed2, hRed);
    inRange(hsv, Scalar(11, 0, 0), Scalar(21, 255, 255), hOrange);
    inRange(hsv, Scalar(22, 0, 0), Scalar(31, 255, 255), hYellow); // เหลืองแท้ (22..31)
    inRange(hsv, Scalar(32, 0, 0), Scalar(85, 255, 255), hGreen);  // เขียว + เขียวมะนาว/Lime (32..85)
    inRange(hsv, Scalar(136, 0, 0), Scalar(164, 255, 255), hPurple);

    bitwise_and(vividBase, hBlue, blueMask);                    // 4: ฟ้า / น้ำเงิน
    bitwise_and(vividBase, hRed, redMask);                     // 5: แดง / ชมพู
    bitwise_and(vividBase, hOrange, orangeMask);                  // 6: ส้ม / น้ำตาล
    bitwise_and(vividBase, hYellow, yellowMask);                  // 7: เหลือง
    bitwise_and(vividBase, hGreen, greenMask);                   // 8: เขียว
    bitwise_and(vividBase, hPurple, purpleMask);                  // 9: ม่วง

    Mat masks[CC_COUNT] = {
        white, black, gray, navy,
        blueMask, redMask, orangeMask, yellowMask, greenMask, purpleMask
    };

    int best = 0;
    for (int i = 0; i < CC_COUNT; i++) {
        r.ratio[i] = (float)weightedRatioOf(masks[i]);
        if (r.ratio[i] > r.ratio[best]) best = i;
    }
    r.dominant = (ColorClass)best;
    r.mask = masks[best].clone();
    r.dominantBGR = mean(r.roi, r.mask);

    // ---------- 2) เสื้อคลุม: แบ่ง 3 โซนแนวตั้ง ----------
    Mat dark, lightShirt;
    bitwise_or(black, navy, dark);
    inRange(hsv, Scalar(0, 0, std::max(125, p.brightV - 35)), Scalar(179, 155, 255), lightShirt);

    int topH = (int)(H * 0.85);
    Rect zL(W / 12, 0, W / 4, topH);
    Rect zM(W * 3 / 8, 0, W / 4, topH);
    Rect zR(W * 2 / 3, 0, W / 4, topH);
    double dL = ratioOf(dark(zL)), dR = ratioOf(dark(zR)), sM = ratioOf(lightShirt(zM));
    r.hasJacket = (dL > 0.45 && dR > 0.45 && sM > 0.18);

    // ---------- 3a) ตรวจลวดลายก่อน (โฟกัสโซนกลาง 60%) ----------
    Mat g, blur, fullEdges;
    cvtColor(r.roi, g, COLOR_BGR2GRAY);
    GaussianBlur(g, blur, Size(5, 5), 1.2);
    Canny(blur, fullEdges, p.cannyLow, p.cannyLow * 3);

    Rect core(W / 5, H / 5, std::max(1, W * 3 / 5), std::max(1, H * 3 / 5));
    double coreEdgeDensity = (double)countNonZero(fullEdges(core)) / std::max(1, core.area());

    // ---------- 3b) เนกไท ----------
    Rect strip(W * 44 / 100, 0, std::max(W * 12 / 100, 3), (int)(H * 0.82));
    Mat stripDark = dark(strip);
    double sDark = ratioOf(stripDark);

    Rect shirtCol(W * 35 / 100, 0, std::max(W * 30 / 100, 5), (int)(H * 0.82));
    double shirtLightRatio = ratioOf(lightShirt(shirtCol));

    Mat rowAvg;
    reduce(stripDark, rowAvg, 1, REDUCE_AVG, CV_32F);
    Mat rowHit = rowAvg > 100.0;
    double continuity = (double)countNonZero(rowHit) / std::max(1, strip.height);

    bool isNeutralOrBlue = (r.dominant <= CC_BLUE);
    r.hasTie = (isNeutralOrBlue && coreEdgeDensity < p.textureThresh * 1.4
        && sDark > 0.45 && shirtLightRatio > 0.22 && continuity > 0.55);

    r.edges = fullEdges;
    Mat edgesForDensity = fullEdges.clone();
    if (r.hasTie) edgesForDensity(strip).setTo(0);
    r.edgeDensity = (double)countNonZero(edgesForDensity(core)) / std::max(1, core.area());
    r.hasPattern = r.edgeDensity > p.textureThresh;

    // ---------- 4) สรุปประเภทชุด ----------
    bool isVividColor = (r.dominant >= CC_BLUE);
    if (r.hasPattern || isVividColor) { r.outfit = OT_FLASHY_CASUAL;   r.politeLevel = 0; }
    else if (r.hasJacket) { r.outfit = OT_FORMAL_JACKET;   r.politeLevel = 2; }
    else if (r.dominant == CC_WHITE) { r.outfit = OT_STUDENT_UNIFORM; r.politeLevel = 2; }
    else { r.outfit = OT_PLAIN_CASUAL;    r.politeLevel = 1; }

    r.valid = true;
    return r;
}