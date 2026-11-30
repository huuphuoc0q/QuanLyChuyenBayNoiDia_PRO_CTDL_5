#include "Validation.h"
#include <cctype>
#include <iostream>
#include <sstream>
#include <windows.h>

namespace Validation {

    bool empty(const std::string& s) {
        if (s.empty()) {
            return true;
        }
        for (char c : s) {
            if (!std::isspace(static_cast<unsigned char>(c))) {
                return false;
            }
        }
        return true;
    }

    bool validCMND(const std::string& cmnd) {
        if (cmnd.length() != 12) {
            return false;
        }
        for (char c : cmnd) {
            if (!std::isdigit(static_cast<unsigned char>(c))) {
                return false;
            }
        }
        return true;
    }

    std::string trimAndStandardizeSpace(const std::string& s) {
        std::stringstream ss(s);
        std::string word;
        std::string kq = "";
        while (ss >> word) {
            if (!kq.empty()) {
                kq += " ";
            }
            kq += word;
        }
        return kq;
    }

    std::string toUpperCase(std::string s) {
        for (char& c : s) {
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        }
        return s;
    }

    bool validSoHieuMB(const std::string& soHieuMB) {
        if (soHieuMB.empty()) {
            return false;
        }
        for (char c : soHieuMB) {
            if (!std::isalnum(static_cast<unsigned char>(c)) && c != '-') {
                return false;
            }
        }
        return true;
    }

    std::string chuanHoa(std::string& s){
        if (s.empty()) return s;

        const int wideLength = MultiByteToWideChar(
            CP_UTF8, MB_ERR_INVALID_CHARS, s.c_str(),
            static_cast<int>(s.size()), nullptr, 0);
        if (wideLength <= 0) {
            std::cerr << "Lỗi chuẩn hóa tên: dữ liệu không phải UTF-8 hợp lệ.\n";
            return s;
        }

        std::wstring wideName(static_cast<std::size_t>(wideLength), L'\0');
        if (MultiByteToWideChar(
                CP_UTF8, MB_ERR_INVALID_CHARS, s.c_str(),
                static_cast<int>(s.size()), &wideName[0], wideLength) != wideLength) {
            std::cerr << "Lỗi chuẩn hóa tên: không thể chuyển tên sang Unicode.\n";
            return s;
        }

        std::wstring standardizedName;
        bool capitalizeNext = true;
        for (std::size_t i = 0; i < wideName.size();) {
            if (wideName[i] == L' ') {
                standardizedName.push_back(wideName[i++]);
                capitalizeNext = true;
                continue;
            }

            std::size_t characterLength = 1;
            if (wideName[i] >= 0xD800 && wideName[i] <= 0xDBFF &&
                i + 1 < wideName.size() &&
                wideName[i + 1] >= 0xDC00 && wideName[i + 1] <= 0xDFFF) {
                characterLength = 2;
            }

            const DWORD mapFlag = capitalizeNext ? LCMAP_UPPERCASE : LCMAP_LOWERCASE;
            const int mappedLength = LCMapStringW(
                MAKELCID(MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), SORT_DEFAULT),
                mapFlag, wideName.data() + i,
                static_cast<int>(characterLength), nullptr, 0);
            if (mappedLength <= 0) {
                std::cerr << "Lỗi chuẩn hóa tên: không thể đổi kiểu chữ Unicode.\n";
                return s;
            }

            std::wstring mappedCharacter(static_cast<std::size_t>(mappedLength), L'\0');
            if (LCMapStringW(
                    MAKELCID(MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), SORT_DEFAULT),
                    mapFlag, wideName.data() + i,
                    static_cast<int>(characterLength), &mappedCharacter[0],
                    mappedLength) != mappedLength) {
                std::cerr << "Lỗi chuẩn hóa tên: không thể đổi kiểu chữ Unicode.\n";
                return s;
            }

            standardizedName += mappedCharacter;
            i += characterLength;
            capitalizeNext = false;
        }

        const int utf8Length = WideCharToMultiByte(
            CP_UTF8, 0, standardizedName.c_str(),
            static_cast<int>(standardizedName.size()), nullptr, 0,
            nullptr, nullptr);
        if (utf8Length <= 0) {
            std::cerr << "Lỗi chuẩn hóa tên: không thể chuyển tên Unicode sang UTF-8.\n";
            return s;
        }

        std::string utf8Name(static_cast<std::size_t>(utf8Length), '\0');
        if (WideCharToMultiByte(
                CP_UTF8, 0, standardizedName.c_str(),
                static_cast<int>(standardizedName.size()), &utf8Name[0],
                utf8Length, nullptr, nullptr) != utf8Length) {
            std::cerr << "Lỗi chuẩn hóa tên: không thể chuyển tên Unicode sang UTF-8.\n";
            return s;
        }

        s = utf8Name;
        return s;
    }
    
}
