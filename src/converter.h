#pragma once
#include <string>
#include <windows.h>

std::wstring UnicodeToBijoy(const std::wstring& input);
std::wstring BijoyToUnicode(const std::wstring& input);

// Call once after loading Bijoy font to detect correct encoding for display
void InitBijoyDisplayEncoding(HFONT hBijoyFont);

// Convert Bijoy output for display in a Unicode edit control with SutonnyMJ font
std::wstring BijoyForDisplay(const std::wstring& bijoyText);
