#pragma once
#include "AnalysisSnapshot.h"

namespace AttireAnalyzer {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class VisionDetailForm : public System::Windows::Forms::Form
	{
	public:
		VisionDetailForm(void)
		{
			InitializeComponent();
			this->DoubleBuffered = true;

			this->tbSat->Scroll += gcnew System::EventHandler(this, &VisionDetailForm::tb_Scroll);
			this->tbCanny->Scroll += gcnew System::EventHandler(this, &VisionDetailForm::tb_Scroll);
			this->tbTexture->Scroll += gcnew System::EventHandler(this, &VisionDetailForm::tb_Scroll);
			this->btnClearHistory->Click += gcnew System::EventHandler(this, &VisionDetailForm::btnClearHistory_Click);
			this->Resize += gcnew System::EventHandler(this, &VisionDetailForm::VisionDetailForm_Resize);
			LayoutTopSection();
		}

	protected:
		~VisionDetailForm()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::PictureBox^ pbRoi;
	private: System::Windows::Forms::PictureBox^ pbMask;
	private: System::Windows::Forms::PictureBox^ pbEdges;
	private: System::Windows::Forms::TrackBar^ tbSat;
	private: System::Windows::Forms::TrackBar^ tbCanny;
	private: System::Windows::Forms::TrackBar^ tbTexture;
	private: System::Windows::Forms::Label^ lblSat;
	private: System::Windows::Forms::Label^ lblCanny;
	private: System::Windows::Forms::Label^ lblTexture;
	private: System::Windows::Forms::DataGridView^ dgvHistory;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Column1;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Column2;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Column3;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Column4;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Column5;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ Column6;
	private: System::Windows::Forms::Label^ lblTitleRoi;
	private: System::Windows::Forms::Label^ lblTitleMask;
	private: System::Windows::Forms::Label^ lblTitleEdges;
	private: System::Windows::Forms::Label^ lblHistoryTitle;
	private: System::Windows::Forms::Button^ btnClearHistory;
	private: System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->pbRoi = (gcnew System::Windows::Forms::PictureBox());
			   this->pbMask = (gcnew System::Windows::Forms::PictureBox());
			   this->pbEdges = (gcnew System::Windows::Forms::PictureBox());
			   this->tbSat = (gcnew System::Windows::Forms::TrackBar());
			   this->tbCanny = (gcnew System::Windows::Forms::TrackBar());
			   this->tbTexture = (gcnew System::Windows::Forms::TrackBar());
			   this->lblSat = (gcnew System::Windows::Forms::Label());
			   this->lblCanny = (gcnew System::Windows::Forms::Label());
			   this->lblTexture = (gcnew System::Windows::Forms::Label());
			   this->dgvHistory = (gcnew System::Windows::Forms::DataGridView());
			   this->Column1 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			   this->Column2 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			   this->Column3 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			   this->Column4 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			   this->Column5 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			   this->Column6 = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			   this->lblTitleRoi = (gcnew System::Windows::Forms::Label());
			   this->lblTitleMask = (gcnew System::Windows::Forms::Label());
			   this->lblTitleEdges = (gcnew System::Windows::Forms::Label());
			   this->lblHistoryTitle = (gcnew System::Windows::Forms::Label());
			   this->btnClearHistory = (gcnew System::Windows::Forms::Button());
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbRoi))->BeginInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbMask))->BeginInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbEdges))->BeginInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->tbSat))->BeginInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->tbCanny))->BeginInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->tbTexture))->BeginInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvHistory))->BeginInit();
			   this->SuspendLayout();
			   // 
			   // lblTitleRoi
			   // 
			   this->lblTitleRoi->AutoSize = true;
			   this->lblTitleRoi->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.0F, System::Drawing::FontStyle::Bold));
			   this->lblTitleRoi->ForeColor = System::Drawing::Color::FromArgb(30, 41, 59);
			   this->lblTitleRoi->Location = System::Drawing::Point(18, 14);
			   this->lblTitleRoi->Name = L"lblTitleRoi";
			   this->lblTitleRoi->Size = System::Drawing::Size(138, 23);
			   this->lblTitleRoi->Text = L"1. ภาพตัดส่วน (ROI)";
			   // 
			   // pbRoi
			   // 
			   this->pbRoi->BackColor = System::Drawing::Color::FromArgb(24, 27, 34);
			   this->pbRoi->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->pbRoi->Location = System::Drawing::Point(18, 42);
			   this->pbRoi->Name = L"pbRoi";
			   this->pbRoi->Size = System::Drawing::Size(240, 235);
			   this->pbRoi->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			   this->pbRoi->TabIndex = 0;
			   this->pbRoi->TabStop = false;
			   // 
			   // lblTitleMask
			   // 
			   this->lblTitleMask->AutoSize = true;
			   this->lblTitleMask->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.0F, System::Drawing::FontStyle::Bold));
			   this->lblTitleMask->ForeColor = System::Drawing::Color::FromArgb(30, 41, 59);
			   this->lblTitleMask->Location = System::Drawing::Point(272, 14);
			   this->lblTitleMask->Name = L"lblTitleMask";
			   this->lblTitleMask->Size = System::Drawing::Size(162, 23);
			   this->lblTitleMask->Text = L"2. หน้ากากสี (HSV Mask)";
			   // 
			   // pbMask
			   // 
			   this->pbMask->BackColor = System::Drawing::Color::FromArgb(24, 27, 34);
			   this->pbMask->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->pbMask->Location = System::Drawing::Point(272, 42);
			   this->pbMask->Name = L"pbMask";
			   this->pbMask->Size = System::Drawing::Size(240, 235);
			   this->pbMask->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			   this->pbMask->TabIndex = 1;
			   this->pbMask->TabStop = false;
			   // 
			   // lblTitleEdges
			   // 
			   this->lblTitleEdges->AutoSize = true;
			   this->lblTitleEdges->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.0F, System::Drawing::FontStyle::Bold));
			   this->lblTitleEdges->ForeColor = System::Drawing::Color::FromArgb(30, 41, 59);
			   this->lblTitleEdges->Location = System::Drawing::Point(526, 14);
			   this->lblTitleEdges->Name = L"lblTitleEdges";
			   this->lblTitleEdges->Size = System::Drawing::Size(184, 23);
			   this->lblTitleEdges->Text = L"3. เส้นขอบ (Canny Edges)";
			   // 
			   // pbEdges
			   // 
			   this->pbEdges->BackColor = System::Drawing::Color::FromArgb(24, 27, 34);
			   this->pbEdges->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->pbEdges->Location = System::Drawing::Point(526, 42);
			   this->pbEdges->Name = L"pbEdges";
			   this->pbEdges->Size = System::Drawing::Size(240, 235);
			   this->pbEdges->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			   this->pbEdges->TabIndex = 2;
			   this->pbEdges->TabStop = false;
			   // 
			   // lblSat
			   // 
			   this->lblSat->AutoSize = true;
			   this->lblSat->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.0F, System::Drawing::FontStyle::Bold));
			   this->lblSat->ForeColor = System::Drawing::Color::FromArgb(30, 41, 59);
			   this->lblSat->Location = System::Drawing::Point(786, 20);
			   this->lblSat->Name = L"lblSat";
			   this->lblSat->Size = System::Drawing::Size(113, 23);
			   this->lblSat->Text = L"Saturation: 45";
			   // 
			   // tbSat
			   // 
			   this->tbSat->Location = System::Drawing::Point(786, 46);
			   this->tbSat->Maximum = 200;
			   this->tbSat->Minimum = 10;
			   this->tbSat->Name = L"tbSat";
			   this->tbSat->Size = System::Drawing::Size(290, 45);
			   this->tbSat->TabIndex = 3;
			   this->tbSat->TickFrequency = 20;
			   this->tbSat->Value = 45;
			   // 
			   // lblCanny
			   // 
			   this->lblCanny->AutoSize = true;
			   this->lblCanny->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.0F, System::Drawing::FontStyle::Bold));
			   this->lblCanny->ForeColor = System::Drawing::Color::FromArgb(30, 41, 59);
			   this->lblCanny->Location = System::Drawing::Point(786, 106);
			   this->lblCanny->Name = L"lblCanny";
			   this->lblCanny->Size = System::Drawing::Size(114, 23);
			   this->lblCanny->Text = L"Canny low: 60";
			   // 
			   // tbCanny
			   // 
			   this->tbCanny->Location = System::Drawing::Point(786, 132);
			   this->tbCanny->Maximum = 200;
			   this->tbCanny->Minimum = 10;
			   this->tbCanny->Name = L"tbCanny";
			   this->tbCanny->Size = System::Drawing::Size(290, 45);
			   this->tbCanny->TabIndex = 4;
			   this->tbCanny->TickFrequency = 20;
			   this->tbCanny->Value = 60;
			   // 
			   // lblTexture
			   // 
			   this->lblTexture->AutoSize = true;
			   this->lblTexture->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.0F, System::Drawing::FontStyle::Bold));
			   this->lblTexture->ForeColor = System::Drawing::Color::FromArgb(30, 41, 59);
			   this->lblTexture->Location = System::Drawing::Point(786, 192);
			   this->lblTexture->Name = L"lblTexture";
			   this->lblTexture->Size = System::Drawing::Size(116, 23);
			   this->lblTexture->Text = L"Texture: 0.090";
			   // 
			   // tbTexture
			   // 
			   this->tbTexture->Location = System::Drawing::Point(786, 218);
			   this->tbTexture->Maximum = 300;
			   this->tbTexture->Minimum = 10;
			   this->tbTexture->Name = L"tbTexture";
			   this->tbTexture->Size = System::Drawing::Size(290, 45);
			   this->tbTexture->TabIndex = 5;
			   this->tbTexture->TickFrequency = 30;
			   this->tbTexture->Value = 90;
			   // 
			   // lblHistoryTitle
			   // 
			   this->lblHistoryTitle->AutoSize = true;
			   this->lblHistoryTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.5F, System::Drawing::FontStyle::Bold));
			   this->lblHistoryTitle->ForeColor = System::Drawing::Color::FromArgb(30, 41, 59);
			   this->lblHistoryTitle->Location = System::Drawing::Point(18, 296);
			   this->lblHistoryTitle->Name = L"lblHistoryTitle";
			   this->lblHistoryTitle->Size = System::Drawing::Size(147, 24);
			   this->lblHistoryTitle->Text = L"ประวัติการวิเคราะห์";
			   // 
			   // btnClearHistory
			   // 
			   this->btnClearHistory->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			   this->btnClearHistory->BackColor = System::Drawing::Color::White;
			   this->btnClearHistory->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(203, 213, 225);
			   this->btnClearHistory->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			   this->btnClearHistory->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.0F));
			   this->btnClearHistory->ForeColor = System::Drawing::Color::FromArgb(71, 85, 105);
			   this->btnClearHistory->Location = System::Drawing::Point(956, 292);
			   this->btnClearHistory->Name = L"btnClearHistory";
			   this->btnClearHistory->Size = System::Drawing::Size(120, 30);
			   this->btnClearHistory->TabIndex = 14;
			   this->btnClearHistory->Text = L"ล้างประวัติ";
			   this->btnClearHistory->UseVisualStyleBackColor = false;
			   // 
			   // dgvHistory
			   // 
			   this->dgvHistory->AllowUserToAddRows = false;
			   this->dgvHistory->AllowUserToDeleteRows = false;
			   this->dgvHistory->AlternatingRowsDefaultCellStyle->BackColor = System::Drawing::Color::FromArgb(248, 250, 252);
			   this->dgvHistory->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				   | System::Windows::Forms::AnchorStyles::Left)
				   | System::Windows::Forms::AnchorStyles::Right));
			   this->dgvHistory->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			   this->dgvHistory->BackgroundColor = System::Drawing::Color::White;
			   this->dgvHistory->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			   this->dgvHistory->CellBorderStyle = System::Windows::Forms::DataGridViewCellBorderStyle::SingleHorizontal;
			   this->dgvHistory->ColumnHeadersBorderStyle = System::Windows::Forms::DataGridViewHeaderBorderStyle::None;
			   this->dgvHistory->ColumnHeadersDefaultCellStyle->BackColor = System::Drawing::Color::FromArgb(32, 36, 45);
			   this->dgvHistory->ColumnHeadersDefaultCellStyle->ForeColor = System::Drawing::Color::White;
			   this->dgvHistory->ColumnHeadersDefaultCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F, System::Drawing::FontStyle::Bold));
			   this->dgvHistory->ColumnHeadersHeight = 34;
			   this->dgvHistory->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
			   this->dgvHistory->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(6) {
				   this->Column1, this->Column2,
					   this->Column3, this->Column4, this->Column5, this->Column6
			   });
			   this->dgvHistory->DefaultCellStyle->BackColor = System::Drawing::Color::White;
			   this->dgvHistory->DefaultCellStyle->ForeColor = System::Drawing::Color::FromArgb(30, 41, 59);
			   this->dgvHistory->DefaultCellStyle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9.5F));
			   this->dgvHistory->DefaultCellStyle->SelectionBackColor = System::Drawing::Color::FromArgb(224, 242, 254);
			   this->dgvHistory->DefaultCellStyle->SelectionForeColor = System::Drawing::Color::FromArgb(15, 23, 42);
			   this->dgvHistory->EnableHeadersVisualStyles = false;
			   this->dgvHistory->GridColor = System::Drawing::Color::FromArgb(226, 232, 240);
			   this->dgvHistory->Location = System::Drawing::Point(18, 328);
			   this->dgvHistory->Name = L"dgvHistory";
			   this->dgvHistory->ReadOnly = true;
			   this->dgvHistory->RowHeadersVisible = false;
			   this->dgvHistory->RowTemplate->Height = 30;
			   this->dgvHistory->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dgvHistory->Size = System::Drawing::Size(1058, 250);
			   this->dgvHistory->TabIndex = 9;
			   // 
			   // Column1
			   // 
			   this->Column1->FillWeight = 65;
			   this->Column1->HeaderText = L"เวลา";
			   this->Column1->Name = L"Column1";
			   this->Column1->ReadOnly = true;
			   // 
			   // Column2
			   // 
			   this->Column2->FillWeight = 80;
			   this->Column2->HeaderText = L"สีหลัก";
			   this->Column2->Name = L"Column2";
			   this->Column2->ReadOnly = true;
			   // 
			   // Column3
			   // 
			   this->Column3->FillWeight = 75;
			   this->Column3->HeaderText = L"เสื้อคลุม";
			   this->Column3->Name = L"Column3";
			   this->Column3->ReadOnly = true;
			   // 
			   // Column4
			   // 
			   this->Column4->FillWeight = 70;
			   this->Column4->HeaderText = L"เนกไท";
			   this->Column4->Name = L"Column4";
			   this->Column4->ReadOnly = true;
			   // 
			   // Column5
			   // 
			   this->Column5->FillWeight = 75;
			   this->Column5->HeaderText = L"ลวดลาย";
			   this->Column5->Name = L"Column5";
			   this->Column5->ReadOnly = true;
			   // 
			   // Column6
			   // 
			   this->Column6->FillWeight = 160;
			   this->Column6->HeaderText = L"สรุปการแต่งกาย";
			   this->Column6->Name = L"Column6";
			   this->Column6->ReadOnly = true;
			   // 
			   // VisionDetailForm
			   // 
			   this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->BackColor = System::Drawing::Color::FromArgb(241, 245, 249);
			   this->ClientSize = System::Drawing::Size(1094, 596);
			   this->Controls->Add(this->btnClearHistory);
			   this->Controls->Add(this->lblHistoryTitle);
			   this->Controls->Add(this->lblTitleEdges);
			   this->Controls->Add(this->lblTitleMask);
			   this->Controls->Add(this->lblTitleRoi);
			   this->Controls->Add(this->dgvHistory);
			   this->Controls->Add(this->lblTexture);
			   this->Controls->Add(this->lblCanny);
			   this->Controls->Add(this->lblSat);
			   this->Controls->Add(this->tbTexture);
			   this->Controls->Add(this->tbCanny);
			   this->Controls->Add(this->tbSat);
			   this->Controls->Add(this->pbEdges);
			   this->Controls->Add(this->pbMask);
			   this->Controls->Add(this->pbRoi);
			   this->MinimumSize = System::Drawing::Size(1020, 560);
			   this->Name = L"VisionDetailForm";
			   this->StartPosition = System::Windows::Forms::FormStartPosition::Manual;
			   this->Location = System::Drawing::Point(40, 40);
			   this->Text = L"VisionDetailForm - รายละเอียดการประมวลผลและปรับค่าเกณฑ์";
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbRoi))->EndInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbMask))->EndInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pbEdges))->EndInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->tbSat))->EndInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->tbCanny))->EndInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->tbTexture))->EndInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvHistory))->EndInit();
			   this->ResumeLayout(false);
			   this->PerformLayout();
		   }
#pragma endregion

	public:
		event System::EventHandler^ ParamsChanged;

		property int    SatThresh { int    get() { return tbSat->Value; } }
		property int    CannyLow { int    get() { return tbCanny->Value; } }
		property double TextureThresh { double get() { return tbTexture->Value / 1000.0; } }

		void SetParams(int sat, int canny, double tex)
		{
			tbSat->Value = sat; tbCanny->Value = canny; tbTexture->Value = (int)(tex * 1000);
			UpdateLabels();
		}

		void ShowSnapshot(AnalysisSnapshot^ s)
		{
			Swap(pbRoi, s->Roi); Swap(pbMask, s->Mask); Swap(pbEdges, s->Edges);
		}

		void AddHistory(AnalysisSnapshot^ s)
		{
			String^ yes = L"มี"; String^ no = L"ไม่มี";
			int idx = dgvHistory->Rows->Add(gcnew array<Object^>{
				DateTime::Now.ToString("HH:mm:ss"), s->ColorName,
					s->HasJacket ? yes : no, s->HasTie ? yes : no, s->HasPattern ? yes : no, s->OutfitName });
			dgvHistory->ClearSelection();
			dgvHistory->FirstDisplayedScrollingRowIndex = idx;
		}

		// อัปเดตแถวล่าสุดทันทีเมื่อเลื่อน TrackBar (ไม่เพิ่มแถวซ้ำ)
		void UpdateLatestHistory(AnalysisSnapshot^ s)
		{
			if (dgvHistory->Rows->Count == 0) {
				AddHistory(s);
				return;
			}
			String^ yes = L"มี"; String^ no = L"ไม่มี";
			DataGridViewRow^ row = dgvHistory->Rows[dgvHistory->Rows->Count - 1];
			row->Cells[1]->Value = s->ColorName;
			row->Cells[2]->Value = s->HasJacket ? yes : no;
			row->Cells[3]->Value = s->HasTie ? yes : no;
			row->Cells[4]->Value = s->HasPattern ? yes : no;
			row->Cells[5]->Value = s->OutfitName;
		}

	private:
		void LayoutTopSection()
		{
			int w = this->ClientSize.Width;
			int margin = 18;
			int gap = 14;
			int sliderColW = Math::Max(270, w / 4);
			int previewsTotalW = w - (margin * 2) - sliderColW - gap;
			int boxW = Math::Max(200, (previewsTotalW - (gap * 2)) / 3);
			int boxH = Math::Min(310, Math::Max(220, (int)(boxW * 0.92)));

			lblTitleRoi->Location = System::Drawing::Point(margin, 14);
			pbRoi->Location = System::Drawing::Point(margin, 42);
			pbRoi->Size = System::Drawing::Size(boxW, boxH);

			int x2 = margin + boxW + gap;
			lblTitleMask->Location = System::Drawing::Point(x2, 14);
			pbMask->Location = System::Drawing::Point(x2, 42);
			pbMask->Size = System::Drawing::Size(boxW, boxH);

			int x3 = x2 + boxW + gap;
			lblTitleEdges->Location = System::Drawing::Point(x3, 14);
			pbEdges->Location = System::Drawing::Point(x3, 42);
			pbEdges->Size = System::Drawing::Size(boxW, boxH);

			int sx = x3 + boxW + gap + 6;
			int sw = w - sx - margin;
			lblSat->Location = System::Drawing::Point(sx, 20);
			tbSat->Location = System::Drawing::Point(sx, 46);
			tbSat->Width = sw;

			lblCanny->Location = System::Drawing::Point(sx, 106);
			tbCanny->Location = System::Drawing::Point(sx, 132);
			tbCanny->Width = sw;

			lblTexture->Location = System::Drawing::Point(sx, 192);
			tbTexture->Location = System::Drawing::Point(sx, 218);
			tbTexture->Width = sw;

			int tableTop = 42 + boxH + 18;
			lblHistoryTitle->Location = System::Drawing::Point(margin, tableTop);
			btnClearHistory->Location = System::Drawing::Point(w - margin - btnClearHistory->Width, tableTop - 4);
			dgvHistory->Location = System::Drawing::Point(margin, tableTop + 32);
			dgvHistory->Size = System::Drawing::Size(w - (margin * 2), this->ClientSize.Height - (tableTop + 32) - margin);
		}

		void VisionDetailForm_Resize(Object^ sender, EventArgs^ e)
		{
			LayoutTopSection();
		}

		void btnClearHistory_Click(Object^ sender, EventArgs^ e)
		{
			dgvHistory->Rows->Clear();
		}

		void Swap(PictureBox^ pb, Bitmap^ bmp)
		{
			Image^ old = pb->Image;
			pb->Image = bmp;
			if (old != nullptr) delete old;
		}
		void UpdateLabels()
		{
			lblSat->Text = L"Saturation: " + tbSat->Value;
			lblCanny->Text = L"Canny low: " + tbCanny->Value;
			lblTexture->Text = L"Texture: " + TextureThresh.ToString("0.000");
		}
		void tb_Scroll(Object^ sender, EventArgs^ e)
		{
			UpdateLabels();
			ParamsChanged(this, EventArgs::Empty);
		}
	};
}