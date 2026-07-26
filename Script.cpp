#include <iostream>
#include <string>
#include <windows.h>

const std::wstring RU_LOWER = L"абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
const std::wstring RU_UPPER = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
const std::wstring EN_LOWER = L"abcdefghijklmnopqrstuvwxyz";
const std::wstring EN_UPPER = L"ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const std::wstring SPECIALS = L" !%$#@?*()-_=+";

std::wstring caesar(std::wstring x, int y){
    for (wchar_t& c : x){
        if (SPECIALS.find(c) != std::wstring::npos) {
            continue;
        }

        size_t index = EN_LOWER.find(c);
        if (index != std::wstring::npos) {
            c = EN_LOWER[(index + y) % 26];
            continue;
        }

        size_t index_h = EN_UPPER.find(c);
        if (index_h != std::wstring::npos) {
            c = EN_UPPER[(index_h + y) % 26];
            continue;
        }

        size_t index_ru = RU_LOWER.find(c);
        if (index_ru != std::wstring::npos) {
            c = RU_LOWER[(index_ru + y) % 33];
            continue;
        }

        size_t index_ruh = RU_UPPER.find(c);
        if (index_ruh != std::wstring::npos) {
            c = RU_UPPER[(index_ruh + y) % 33];
            continue;
        }
    }
    return x;
}

int main(){
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, "ru_RU.UTF-8");

    while(true){
        std::wcout << L"Введите текст для шифрования!\n";
        std::wcout << L"Input text for encryption!\n";

        std::wstring text;
        std::getline(std::wcin, text);

        if (text == L"exit"){
            break;
        }

        std::wcout << caesar(text, 3) << L"\n\n";
    }

    return 0;
}
