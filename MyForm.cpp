#include "MyForm.h" 

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute] // Атрибут для коректної роботи віконного інтерфейсу
int main(array<String^>^ args) {
    // Вмикаємо візуальні стилі Windows
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    // Створюємо та запускаємо форму
    // Project9 — це назва вашого простору імен (namespace) із заголовочного файлу
    Project9::MyForm^ form = gcnew Project9::MyForm();
    Application::Run(form);

    return 0;
}