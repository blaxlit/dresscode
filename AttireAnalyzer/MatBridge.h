// MatBridge.h - cv::Mat -> System::Drawing::Bitmap (copy จริง ไม่ผูกอายุกับ Mat)
#pragma once
#include <cstring>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Imaging;

public ref class MatBridge abstract sealed {
public:
    // รับ CV_8UC1 / CV_8UC3 / CV_8UC4 ; คืน nullptr ถ้า Mat ว่าง
    static Bitmap^ ToBitmap(const cv::Mat& src)
    {
        if (src.empty() || src.depth() != CV_8U) return nullptr;
        cv::Mat bgr;
        if (src.channels() == 1)      cv::cvtColor(src, bgr, cv::COLOR_GRAY2BGR);
        else if (src.channels() == 4) cv::cvtColor(src, bgr, cv::COLOR_BGRA2BGR);
        else                          bgr = src;

        Bitmap^ bmp = gcnew Bitmap(bgr.cols, bgr.rows, PixelFormat::Format24bppRgb);
        BitmapData^ d = bmp->LockBits(System::Drawing::Rectangle(0, 0, bgr.cols, bgr.rows),
                                      ImageLockMode::WriteOnly, PixelFormat::Format24bppRgb);
        unsigned char* dst = (unsigned char*)d->Scan0.ToPointer();
        for (int y = 0; y < bgr.rows; y++)
            memcpy(dst + y * d->Stride, bgr.ptr(y), bgr.cols * 3);   // stride ของ Bitmap ปัดเป็นทวีคูณ 4 จึงต้องก๊อปทีละแถว
        bmp->UnlockBits(d);
        return bmp;
    }
};
