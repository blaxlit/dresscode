#pragma once
#include <msclr/marshal_cppstd.h>
#include "AnalysisSnapshot.h"
#include "VisionDetailForm.h"
#include <opencv2/videoio.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

namespace AttireAnalyzer {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class MainForm : public System::Windows::Forms::Form
	{
	public:
		MainForm(void)
		{
			InitializeComponent();
			this->DoubleBuffered = true;

			frame = new cv::Mat();
			displayFrame = new cv::Mat();
			roiMat = new cv::Mat();
			prm = new AttireParams();
			cap = new cv::VideoCapture();
			roiRect = new cv::Rect();
			dragging = false;
			isVideo = false;
			tick = 0;

			this->btnOpenImage->Click += gcnew System::EventHandler(this, &MainForm::btnOpenImage_Click);
			this->btnOpenVideo->Click += gcnew System::EventHandler(this, &MainForm::btnOpenVideo_Click);
			this->btnWebcam->Click += gcnew System::EventHandler(this, &MainForm::btnWebcam_Click);
			this->btnClearRoi->Click += gcnew System::EventHandler(this, &MainForm::btnClearRoi_Click);
			this->btnOpenDetail->Click += gcnew System::EventHandler(this, &MainForm::btnOpenDetail_Click);
			this->timerCam->Tick += gcnew System::EventHandler(this, &MainForm::timerCam_Tick);
			this->pbMain->MouseDown += gcnew System::Windows::Forms::MouseEventHandler(this, &MainForm::pbMain_MouseDown);
			this->pbMain->MouseMove += gcnew System::Windows::Forms::MouseEventHandler(this, &MainForm::pbMain_MouseMove);
			this->pbMain->MouseUp += gcnew System::Windows::Forms::MouseEventHandler(this, &MainForm::pbMain_MouseUp);
			this->pbMain->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MainForm::pbMain_Paint);
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &MainForm::MainForm_FormClosing);
		}

	private: System::Windows::Forms::PictureBox^ pbMain;
	private: System::Windows::Forms::Label^ lblResult;
	private: System::Windows::Forms::Panel^ panelColor;
	private: System::Windows::Forms::Panel^ pnlSidebar;
	private: System::Windows::Forms::Button^ btnOpenImage;
	private: System::Windows::Forms::Button^ btnOpenVideo;
	private: System::Windows::Forms::Button^ btnWebcam;
	private: System::Windows::Forms::Button^ btnClearRoi;
	private: System::Windows::Forms::Button^ btnOpenDetail;
	private: System::Windows::Forms::Timer^ timerCam;
	private: System::Windows::Forms::Label^ lblColorTitle;
	private: System::Windows::Forms::Label^ lblSourceTitle;
	private: System::Windows::Forms::Label^ lblToolsTitle;
	private: System::Windows::Forms::Label^ lblHint;
	private: System::ComponentModel::IContainer^ components;

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->components = (gcnew System::ComponentModel::Container());
			   this->pbMain = (gcnew System::Windows::Forms::PictureBox());
			   this->lblResult = (gcnew System::Windows::Forms::Label());
			   this->pnlSidebar = (gcnew System::Windows::Forms::Panel());
			   this->lblHint = (gcnew System::Windows::Forms::Label());
			   this->btnOpenDetail = (gcnew System::Windows::Forms::Button());
			   this->btnClearRoi = (gcnew System::Windows::Forms::Button());
			   this->lblToolsTitle = (gcnew System::Windows::Forms::Label());
			   this->panelColor = (gcnew System::Windows::Forms::Panel());
			   this->lblColorTitle = (gcnew System::Windows::Forms::Label());
			   this->btnWebcam = (gcnew System::Windows::Forms::Button());
			   this->btnOpenVideo = (gcnew System::Windows::Forms::Button());
			   this->btnOpenImage = (gcnew System::Windows::Forms::Button());
			   this->lblSourceTitle = (gcnew System::Windows::Forms::Label());
			   this->timerCam = (gcnew System::Windows::Forms::Timer(this->components));
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbMain))->BeginInit();
			   this->pnlSidebar->SuspendLayout();
			   this->SuspendLayout();
			   // 
			   // pbMain
			   // 
			   this->pbMain->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				   | System::Windows::Forms::AnchorStyles::Left)
				   | System::Windows::Forms::AnchorStyles::Right));
			   this->pbMain->BackColor = System::Drawing::Color::FromArgb(24, 27, 34);
			   this->pbMain->BorderStyle = System::Windows::Forms::BorderStyle::None;
			   this->pbMain->Cursor = System::Windows::Forms::Cursors::Cross;
			   this->pbMain->Location = System::Drawing::Point(14, 14);
			   this->pbMain->Name = L"pbMain";
			   this->pbMain->Size = System::Drawing::Size(740, 520);
			   this->pbMain->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			   this->pbMain->TabIndex = 0;
			   this->pbMain->TabStop = false;
			   // 
			   // lblResult
			   // 
			   this->lblResult->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)
				   | System::Windows::Forms::AnchorStyles::Right));
			   this->lblResult->BackColor = System::Drawing::Color::FromArgb(32, 36, 45);
			   this->lblResult->ForeColor = System::Drawing::Color::White;
			   this->lblResult->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.5F, System::Drawing::FontStyle::Bold));
			   this->lblResult->Location = System::Drawing::Point(14, 544);
			   this->lblResult->Name = L"lblResult";
			   this->lblResult->Padding = System::Windows::Forms::Padding(14, 0, 14, 0);
			   this->lblResult->Size = System::Drawing::Size(976, 46);
			   this->lblResult->TabIndex = 1;
			   this->lblResult->Text = L"พร้อมวิเคราะห์ — เลือกภาพ / วิดีโอ / กล้อง ทางขวา แล้วลากเมาส์ครอบบริเวณเสื้อผ้า";
			   this->lblResult->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			   // 
			   // pnlSidebar
			   // 
			   this->pnlSidebar->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				   | System::Windows::Forms::AnchorStyles::Right));
			   this->pnlSidebar->BackColor = System::Drawing::Color::White;
			   this->pnlSidebar->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->pnlSidebar->Controls->Add(this->lblHint);
			   this->pnlSidebar->Controls->Add(this->btnOpenDetail);
			   this->pnlSidebar->Controls->Add(this->btnClearRoi);
			   this->pnlSidebar->Controls->Add(this->lblToolsTitle);
			   this->pnlSidebar->Controls->Add(this->panelColor);
			   this->pnlSidebar->Controls->Add(this->lblColorTitle);
			   this->pnlSidebar->Controls->Add(this->btnWebcam);
			   this->pnlSidebar->Controls->Add(this->btnOpenVideo);
			   this->pnlSidebar->Controls->Add(this->btnOpenImage);
			   this->pnlSidebar->Controls->Add(this->lblSourceTitle);
			   this->pnlSidebar->Location = System::Drawing::Point(768, 14);
			   this->pnlSidebar->Name = L"pnlSidebar";
			   this->pnlSidebar->Size = System::Drawing::Size(222, 520);
			   this->pnlSidebar->TabIndex = 2;
			   // 
			   // lblSourceTitle
			   // 
			   this->lblSourceTitle->AutoSize = true;
			   this->lblSourceTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			   this->lblSourceTitle->ForeColor = System::Drawing::Color::FromArgb(45, 50, 60);
			   this->lblSourceTitle->Location = System::Drawing::Point(14, 14);
			   this->lblSourceTitle->Name = L"lblSourceTitle";
			   this->lblSourceTitle->Size = System::Drawing::Size(113, 21);
			   this->lblSourceTitle->Text = L"แหล่งข้อมูลภาพ";
			   // 
			   // btnOpenImage
			   // 
			   this->btnOpenImage->BackColor = System::Drawing::Color::FromArgb(37, 99, 235);
			   this->btnOpenImage->FlatAppearance->BorderSize = 0;
			   this->btnOpenImage->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnOpenImage->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			   this->btnOpenImage->ForeColor = System::Drawing::Color::White;
			   this->btnOpenImage->Location = System::Drawing::Point(14, 42);
			   this->btnOpenImage->Name = L"btnOpenImage";
			   this->btnOpenImage->Size = System::Drawing::Size(192, 38);
			   this->btnOpenImage->TabIndex = 0;
			   this->btnOpenImage->Text = L"เปิดภาพ (Image)";
			   this->btnOpenImage->UseVisualStyleBackColor = false;
			   // 
			   // btnOpenVideo
			   // 
			   this->btnOpenVideo->BackColor = System::Drawing::Color::FromArgb(241, 245, 249);
			   this->btnOpenVideo->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(203, 213, 225);
			   this->btnOpenVideo->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnOpenVideo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			   this->btnOpenVideo->ForeColor = System::Drawing::Color::FromArgb(30, 41, 59);
			   this->btnOpenVideo->Location = System::Drawing::Point(14, 88);
			   this->btnOpenVideo->Name = L"btnOpenVideo";
			   this->btnOpenVideo->Size = System::Drawing::Size(192, 36);
			   this->btnOpenVideo->TabIndex = 1;
			   this->btnOpenVideo->Text = L"เปิดวิดีโอ (Video)";
			   this->btnOpenVideo->UseVisualStyleBackColor = false;
			   // 
			   // btnWebcam
			   // 
			   this->btnWebcam->BackColor = System::Drawing::Color::FromArgb(241, 245, 249);
			   this->btnWebcam->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(203, 213, 225);
			   this->btnWebcam->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnWebcam->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			   this->btnWebcam->ForeColor = System::Drawing::Color::FromArgb(30, 41, 59);
			   this->btnWebcam->Location = System::Drawing::Point(14, 132);
			   this->btnWebcam->Name = L"btnWebcam";
			   this->btnWebcam->Size = System::Drawing::Size(192, 36);
			   this->btnWebcam->TabIndex = 2;
			   this->btnWebcam->Text = L"เปิดกล้อง (Webcam)";
			   this->btnWebcam->UseVisualStyleBackColor = false;
			   // 
			   // lblColorTitle
			   // 
			   this->lblColorTitle->AutoSize = true;
			   this->lblColorTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			   this->lblColorTitle->ForeColor = System::Drawing::Color::FromArgb(45, 50, 60);
			   this->lblColorTitle->Location = System::Drawing::Point(14, 186);
			   this->lblColorTitle->Name = L"lblColorTitle";
			   this->lblColorTitle->Size = System::Drawing::Size(119, 21);
			   this->lblColorTitle->Text = L"สีหลักที่ตรวจพบ";
			   // 
			   // panelColor
			   // 
			   this->panelColor->BackColor = System::Drawing::Color::FromArgb(226, 232, 240);
			   this->panelColor->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->panelColor->Location = System::Drawing::Point(14, 214);
			   this->panelColor->Name = L"panelColor";
			   this->panelColor->Size = System::Drawing::Size(192, 64);
			   // 
			   // lblToolsTitle
			   // 
			   this->lblToolsTitle->AutoSize = true;
			   this->lblToolsTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			   this->lblToolsTitle->ForeColor = System::Drawing::Color::FromArgb(45, 50, 60);
			   this->lblToolsTitle->Location = System::Drawing::Point(14, 296);
			   this->lblToolsTitle->Name = L"lblToolsTitle";
			   this->lblToolsTitle->Size = System::Drawing::Size(74, 21);
			   this->lblToolsTitle->Text = L"เครื่องมือ";
			   // 
			   // btnOpenDetail
			   // 
			   this->btnOpenDetail->BackColor = System::Drawing::Color::FromArgb(241, 245, 249);
			   this->btnOpenDetail->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(203, 213, 225);
			   this->btnOpenDetail->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnOpenDetail->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.0F));
			   this->btnOpenDetail->Location = System::Drawing::Point(14, 324);
			   this->btnOpenDetail->Name = L"btnOpenDetail";
			   this->btnOpenDetail->Size = System::Drawing::Size(192, 34);
			   this->btnOpenDetail->TabIndex = 3;
			   this->btnOpenDetail->Text = L"หน้าต่างปรับค่า / ประวัติ";
			   this->btnOpenDetail->UseVisualStyleBackColor = false;
			   // 
			   // btnClearRoi
			   // 
			   this->btnClearRoi->BackColor = System::Drawing::Color::FromArgb(254, 242, 242);
			   this->btnClearRoi->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(254, 202, 202);
			   this->btnClearRoi->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnClearRoi->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.0F));
			   this->btnClearRoi->ForeColor = System::Drawing::Color::FromArgb(185, 28, 28);
			   this->btnClearRoi->Location = System::Drawing::Point(14, 366);
			   this->btnClearRoi->Name = L"btnClearRoi";
			   this->btnClearRoi->Size = System::Drawing::Size(192, 34);
			   this->btnClearRoi->TabIndex = 4;
			   this->btnClearRoi->Text = L"ล้างกรอบ ROI";
			   this->btnClearRoi->UseVisualStyleBackColor = false;
			   // 
			   // lblHint
			   // 
			   this->lblHint->ForeColor = System::Drawing::Color::FromArgb(100, 116, 139);
			   this->lblHint->Font = (gcnew System::Drawing::Font(L"Segoe UI", 8.75F));
			   this->lblHint->Location = System::Drawing::Point(14, 414);
			   this->lblHint->Name = L"lblHint";
			   this->lblHint->Size = System::Drawing::Size(192, 96);
			   this->lblHint->Text = L"วิธีใช้:\r\n1. เลือกภาพ/วิดีโอ/กล้อง\r\n2. ลากเมาส์ครอบเฉพาะช่วงเสื้อ\r\n3. ปรับ Threshold ในหน้าต่างย่อย";
			   // 
			   // timerCam
			   // 
			   this->timerCam->Interval = 33;
			   // 
			   // MainForm
			   // 
			   this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->BackColor = System::Drawing::Color::FromArgb(241, 245, 249);
			   this->ClientSize = System::Drawing::Size(1004, 604);
			   this->Controls->Add(this->pnlSidebar);
			   this->Controls->Add(this->lblResult);
			   this->Controls->Add(this->pbMain);
			   this->MinimumSize = System::Drawing::Size(820, 520);
			   this->Name = L"MainForm";
			   this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			   this->Text = L"AttireAnalyzer - ระบบวิเคราะห์การแต่งกาย";
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbMain))->EndInit();
			   this->pnlSidebar->ResumeLayout(false);
			   this->pnlSidebar->PerformLayout();
			   this->ResumeLayout(false);
		   }
#pragma endregion

	private:
		cv::Mat* frame;
		cv::Mat* displayFrame;
		cv::Mat* roiMat;
		AttireParams* prm;
		VisionDetailForm^ detail;

		~MainForm() { this->!MainForm(); }
		!MainForm() { delete frame; delete displayFrame; delete roiMat; delete prm; delete cap; delete roiRect; frame = displayFrame = roiMat = nullptr; prm = nullptr; }

		void EnsureDetailForm()
		{
			if (detail == nullptr || detail->IsDisposed) {
				detail = gcnew VisionDetailForm();
				detail->SetParams(prm->satThresh, prm->cannyLow, prm->textureThresh);
				detail->ParamsChanged += gcnew System::EventHandler(this, &MainForm::OnParamsChanged);
				detail->Show(this);
			}
			else if (!detail->Visible) {
				detail->Show(this);
			}
		}

		void OnRoiSelected(cv::Rect rect)
		{
			rect &= cv::Rect(0, 0, frame->cols, frame->rows);
			if (rect.width < 9 || rect.height < 9) return;
			*roiMat = (*frame)(rect).clone();
			RunAnalysis(true, false);
		}

		void RunAnalysis(bool addNewLog, bool updateLastLog)
		{
			if (roiMat->empty()) return;
			AttireResult r = AttireAnalyzer::Analyze(*roiMat, *prm);
			if (!r.valid) return;
			AnalysisSnapshot^ s = AnalysisSnapshot::From(r);

			lblResult->Text = s->OutfitName + L"  |  สีหลัก: " + s->ColorName
				+ L"  |  เสื้อคลุม: " + (s->HasJacket ? L"มี" : L"ไม่มี")
				+ L"  |  เนกไท: " + (s->HasTie ? L"มี" : L"ไม่มี")
				+ L"  |  ลวดลาย: " + (s->HasPattern ? L"มี" : L"ไม่มี");
			panelColor->BackColor = s->DominantColor;

			EnsureDetailForm();
			detail->ShowSnapshot(s);
			if (addNewLog) detail->AddHistory(s);
			else if (updateLastLog) detail->UpdateLatestHistory(s);
		}

		void OnParamsChanged(Object^ sender, EventArgs^ e)
		{
			prm->satThresh = detail->SatThresh;
			prm->cannyLow = detail->CannyLow;
			prm->textureThresh = detail->TextureThresh;
			RunAnalysis(false, true);   // อัปเดตผลในแถวล่าสุดแบบ real-time
		}

	private:
		cv::VideoCapture* cap;
		cv::Rect* roiRect;
		bool              dragging;
		int               dragX0, dragY0, dragX1, dragY1;
		bool              isVideo;
		int               tick;

		cv::Point ControlToImage(int cx, int cy)
		{
			float cw = (float)pbMain->ClientSize.Width, ch = (float)pbMain->ClientSize.Height;
			float s = Math::Min(cw / frame->cols, ch / frame->rows);
			if (s <= 0) s = 1;
			float offX = (cw - frame->cols * s) / 2;
			float offY = (ch - frame->rows * s) / 2;
			int x = (int)((cx - offX) / s);
			int y = (int)((cy - offY) / s);
			x = Math::Max(0, Math::Min(frame->cols - 1, x));
			y = Math::Max(0, Math::Min(frame->rows - 1, y));
			return cv::Point(x, y);
		}

		System::Drawing::Rectangle ImageToControlRect(cv::Rect r)
		{
			float cw = (float)pbMain->ClientSize.Width, ch = (float)pbMain->ClientSize.Height;
			float s = Math::Min(cw / frame->cols, ch / frame->rows);
			if (s <= 0) s = 1;
			float offX = (cw - frame->cols * s) / 2;
			float offY = (ch - frame->rows * s) / 2;
			return System::Drawing::Rectangle(
				(int)(r.x * s + offX),
				(int)(r.y * s + offY),
				(int)(r.width * s),
				(int)(r.height * s)
			);
		}

		void UpdateDisplayBitmap()
		{
			if (frame->empty()) return;
			// ย่อภาพแสดงผลไม่เกิน 1280px เพื่อความลื่นไหล (ส่วน frame จริงยังเก็บความละเอียดเต็มสำหรับวิเคราะห์)
			if (frame->cols > 1280) {
				double scale = 1280.0 / frame->cols;
				cv::resize(*frame, *displayFrame, cv::Size(), scale, scale, cv::INTER_LINEAR);
			}
			else {
				*displayFrame = *frame;
			}
			Image^ old = pbMain->Image;
			pbMain->Image = MatBridge::ToBitmap(*displayFrame);
			if (old != nullptr) delete old;
		}

		// วาดกรอบ ROI ด้วย GDI+ ทับบน pbMain โดยตรง -> ลื่น 60+ FPS ไม่ต้อง clone cv::Mat ตอนลากเมาส์
		void pbMain_Paint(Object^ sender, PaintEventArgs^ e)
		{
			if (frame->empty()) return;
			e->Graphics->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;

			if (!roiRect->empty()) {
				System::Drawing::Rectangle rc = ImageToControlRect(*roiRect);
				Pen^ penGreen = gcnew Pen(Color::FromArgb(34, 197, 94), 2.5f);
				e->Graphics->DrawRectangle(penGreen, rc);
				delete penGreen;
			}
			if (dragging) {
				cv::Rect dragR(cv::Point(dragX0, dragY0), cv::Point(dragX1, dragY1));
				System::Drawing::Rectangle rc = ImageToControlRect(dragR);
				Pen^ penYellow = gcnew Pen(Color::FromArgb(250, 204, 21), 2.0f);
				penYellow->DashStyle = System::Drawing::Drawing2D::DashStyle::Dash;
				e->Graphics->DrawRectangle(penYellow, rc);
				delete penYellow;
			}
		}

		void StopSource()
		{
			timerCam->Stop();
			if (cap->isOpened()) cap->release();
			dragging = false;
		}

		void ResetSource()
		{
			StopSource();
			*roiRect = cv::Rect();
			roiMat->release();
		}

		void StartTimer(double fps)
		{
			timerCam->Interval = (fps > 1) ? Math::Max(16, (int)(1000.0 / fps)) : 33;
			tick = 0;
			timerCam->Start();
		}

		void btnOpenImage_Click(Object^ sender, EventArgs^ e)
		{
			OpenFileDialog^ dlg = gcnew OpenFileDialog();
			dlg->Filter = L"Images|*.jpg;*.jpeg;*.png;*.bmp";
			if (dlg->ShowDialog() != System::Windows::Forms::DialogResult::OK) return;

			array<unsigned char>^ bytes = System::IO::File::ReadAllBytes(dlg->FileName);
			if (bytes->Length == 0) return;
			cv::Mat img;
			{
				pin_ptr<unsigned char> pp = &bytes[0];
				cv::Mat buf(1, bytes->Length, CV_8UC1, (void*)pp);
				img = cv::imdecode(buf, cv::IMREAD_COLOR);
			}
			if (img.empty()) { MessageBox::Show(L"เปิดภาพไม่ได้"); return; }

			ResetSource();
			isVideo = false;
			*frame = img;
			UpdateDisplayBitmap();
			pbMain->Invalidate();
		}

		void btnOpenVideo_Click(Object^ sender, EventArgs^ e)
		{
			OpenFileDialog^ dlg = gcnew OpenFileDialog();
			dlg->Filter = L"Video|*.mp4;*.avi;*.mov;*.mkv";
			if (dlg->ShowDialog() != System::Windows::Forms::DialogResult::OK) return;

			ResetSource();
			if (!cap->open(msclr::interop::marshal_as<std::string>(dlg->FileName))) {
				MessageBox::Show(L"เปิดวิดีโอไม่ได้ (ลองย้ายไฟล์ไป path ภาษาอังกฤษ)");
				return;
			}
			isVideo = true;
			StartTimer(cap->get(cv::CAP_PROP_FPS));
		}

		void btnWebcam_Click(Object^ sender, EventArgs^ e)
		{
			ResetSource();
			if (!cap->open(0, cv::CAP_DSHOW)) {
				MessageBox::Show(L"เปิดกล้องไม่ได้");
				return;
			}
			isVideo = false;
			StartTimer(30);
		}

		void btnClearRoi_Click(Object^ sender, EventArgs^ e)
		{
			*roiRect = cv::Rect();
			roiMat->release();
			lblResult->Text = L"ล้างกรอบ ROI แล้ว — ลากเมาส์ครอบบริเวณเสื้อผ้าเพื่อวิเคราะห์ใหม่";
			panelColor->BackColor = System::Drawing::Color::FromArgb(226, 232, 240);
			pbMain->Invalidate();
		}

		void btnOpenDetail_Click(Object^ sender, EventArgs^ e)
		{
			EnsureDetailForm();
			detail->BringToFront();
		}

		void timerCam_Tick(Object^ sender, EventArgs^ e)
		{
			cv::Mat f;
			if (!cap->read(f) || f.empty()) {
				if (isVideo) cap->set(cv::CAP_PROP_POS_FRAMES, 0);
				else         StopSource();
				return;
			}
			*frame = f;
			if (!roiRect->empty() && (++tick % 8) == 0) {
				*roiRect &= cv::Rect(0, 0, frame->cols, frame->rows);
				if (!roiRect->empty()) {
					*roiMat = (*frame)(*roiRect).clone();
					RunAnalysis(false, true);
				}
			}
			UpdateDisplayBitmap();
			pbMain->Invalidate();
		}

		void pbMain_MouseDown(Object^ sender, MouseEventArgs^ e)
		{
			if (e->Button != System::Windows::Forms::MouseButtons::Left || frame->empty()) return;
			cv::Point p = ControlToImage(e->X, e->Y);
			dragX0 = dragX1 = p.x;
			dragY0 = dragY1 = p.y;
			dragging = true;
		}

		void pbMain_MouseMove(Object^ sender, MouseEventArgs^ e)
		{
			if (!dragging) return;
			cv::Point p = ControlToImage(e->X, e->Y);
			dragX1 = p.x; dragY1 = p.y;
			pbMain->Invalidate();   // วาดเส้นประทันทีแบบไม่กระตุก
		}

		void pbMain_MouseUp(Object^ sender, MouseEventArgs^ e)
		{
			if (!dragging) return;
			dragging = false;
			cv::Rect rect(cv::Point(dragX0, dragY0), cv::Point(dragX1, dragY1));
			if (rect.width < 9 || rect.height < 9) { pbMain->Invalidate(); return; }
			*roiRect = rect;
			OnRoiSelected(rect);
			pbMain->Invalidate();
		}

		void MainForm_FormClosing(Object^ sender, FormClosingEventArgs^ e)
		{
			StopSource();
		}
	};
}