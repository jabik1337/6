#pragma once

namespace Project9 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	// КЛАС ДЛЯ ОБРОБКИ МАСИВУ
	ref class ArrayHandler {
	public:
		System::Collections::Generic::List<double>^ data;

		// Конструктор: перетворює рядок на список чисел
		ArrayHandler(String^ input) {
			data = gcnew System::Collections::Generic::List<double>();
			array<Char>^ sep = { ' ', ',', ';' };
			array<String^>^ tokens = input->Split(sep, StringSplitOptions::RemoveEmptyEntries);

			for each (String ^ s in tokens) {
				double val;
				if (Double::TryParse(s, val)) data->Add(val);
			}
		}

		// Метод підрахунку додатних чисел
		int CountPositive() {
			int count = 0;
			for (int i = 0; i < data->Count; i++) {
				if (data[i] > 0) count++;
			}
			return count;
		}

		// Сортування вибором (за спаданням)
		void SortDescending() {
			for (int i = 0; i < data->Count - 1; i++) {
				int max_idx = i;
				for (int j = i + 1; j < data->Count; j++) {
					if (data[j] > data[max_idx]) max_idx = j;
				}
				double temp = data[i];
				data[i] = data[max_idx];
				data[max_idx] = temp;
			}
		}
	};

	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
			richTextBox1->Text = L"Завдання 10\n---\n";
		}

	protected:
		~MyForm() { if (components) delete components; }

	private: System::Windows::Forms::TextBox^ textBox1;
	private: System::Windows::Forms::Button^ button1;
	private: System::Windows::Forms::RichTextBox^ richTextBox1;
	private: System::Windows::Forms::Label^ label1;
	private: System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			   this->button1 = (gcnew System::Windows::Forms::Button());
			   this->richTextBox1 = (gcnew System::Windows::Forms::RichTextBox());
			   this->label1 = (gcnew System::Windows::Forms::Label());
			   this->SuspendLayout();
			   // 
			   // textBox1
			   // 
			   this->textBox1->Location = System::Drawing::Point(50, 150);
			   this->textBox1->Name = L"textBox1";
			   this->textBox1->Size = System::Drawing::Size(150, 22);
			   // 
			   // button1
			   // 
			   this->button1->Location = System::Drawing::Point(50, 200);
			   this->button1->Name = L"button1";
			   this->button1->Size = System::Drawing::Size(150, 40); 
			   this->button1->Text = L"вивести";
			   this->button1->Click += gcnew System::EventHandler(this, &MyForm::button1_Click);
			   // 
			   // richTextBox1
			   // 
			   this->richTextBox1->Location = System::Drawing::Point(250, 100);
			   this->richTextBox1->Name = L"richTextBox1";
			   this->richTextBox1->Size = System::Drawing::Size(200, 200);
			   // 
			   // label1
			   // 
			   this->label1->Text = L"Введіть масив:";
			   this->label1->Location = System::Drawing::Point(50, 120);
			   this->label1->Size = System::Drawing::Size(150, 20);
			   // 
			   // MyForm
			   // 
			   this->ClientSize = System::Drawing::Size(500, 400);
			   this->Controls->Add(this->label1);
			   this->Controls->Add(this->richTextBox1);
			   this->Controls->Add(this->button1);
			   this->Controls->Add(this->textBox1);
			   this->Name = L"MyForm";
			   this->Text = L"Лабораторна робота";
			   this->ResumeLayout(false);
			   this->PerformLayout();
		   }
#pragma endregion

	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
		if (String::IsNullOrWhiteSpace(textBox1->Text)) return;

		ArrayHandler^ handler = gcnew ArrayHandler(textBox1->Text);

		if (handler->data->Count > 0) {
			int pos = handler->CountPositive();
			handler->SortDescending();

			richTextBox1->AppendText(L"Додатних: " + pos + L"\n");
			richTextBox1->AppendText(L"Масив: ");
			for (int i = 0; i < handler->data->Count; i++) {
				richTextBox1->AppendText(handler->data[i] + L" ");
			}
			richTextBox1->AppendText(L"\n---\n");
		}
		textBox1->Clear();
	}
	};
}