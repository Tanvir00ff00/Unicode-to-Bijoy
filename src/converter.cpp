#include "converter.h"
#include "mapping_tables.h"
#include <algorithm>
#include <cstring>

// Helper functions for character classification
static bool IsBanglaConsonant(wchar_t ch) {
    return (ch >= 0x0995 && ch <= 0x09B9) ||
           ch == 0x09DC || ch == 0x09DD || ch == 0x09DF || ch == 0x09CE;
}

static bool IsBanglaKar(wchar_t ch) {
    return (ch >= 0x09BE && ch <= 0x09CC) || ch == 0x09D7;
}

static bool IsBanglaPreKar(wchar_t ch) {
    return ch == 0x09BF || ch == 0x09C7 || ch == 0x09C8;
}

static bool IsHalant(wchar_t ch) {
    return ch == 0x09CD;
}

static int TryMatch(const std::wstring& text, size_t pos, const wchar_t* pattern) {
    size_t plen = wcslen(pattern);
    if (plen == 0 || pos + plen > text.size()) return 0;
    if (text.compare(pos, plen, pattern) == 0) return (int)plen;
    return 0;
}

static bool ApplyMap(const std::wstring& text, size_t& pos, std::wstring& out,
                     const MappingEntry* map, size_t mapSize) {
    for (size_t i = 0; i < mapSize; i++) {
        int matched = TryMatch(text, pos, map[i].from);
        if (matched > 0) {
            out += map[i].to;
            pos += matched;
            return true;
        }
    }
    return false;
}

// Normalization: Strip ZWJ/ZWNJ and handle Nukta
static std::wstring NormalizeUnicode(const std::wstring& input) {
    std::wstring result;
    result.reserve(input.size());
    for (size_t i = 0; i < input.size(); i++) {
        wchar_t ch = input[i];
        if (ch == 0x200C || ch == 0x200D) continue; // Strip invisible control chars
        if (ch == 0x09BC && !result.empty()) { // Nukta
            wchar_t prev = result.back();
            if (prev == 0x09B0) { result.back() = 0x09DC; continue; }
            if (prev == 0x09A2) { result.back() = 0x09DD; continue; }
            if (prev == 0x09AF) { result.back() = 0x09DF; continue; }
        }
        if (ch == 0x09CB) { result += (wchar_t)0x09C7; result += (wchar_t)0x09BE; continue; }
        if (ch == 0x09CC) { result += (wchar_t)0x09C7; result += (wchar_t)0x09D7; continue; }
        result += ch;
    }
    return result;
}

// Reordering: Move Pre-Kars (e, i, oi) to the front of clusters
static std::wstring RearrangePreKars(const std::wstring& input) {
    std::wstring result;
    result.reserve(input.size());
    for (size_t i = 0; i < input.size(); i++) {
        wchar_t ch = input[i];
        if (IsBanglaPreKar(ch)) {
            int j = (int)result.size() - 1;
            if (j >= 0 && IsBanglaConsonant(result[j])) {
                while (j >= 2 && IsHalant(result[j - 1]) && IsBanglaConsonant(result[j - 2])) {
                    j -= 2;
                }
                result.insert(result.begin() + j, ch);
                continue;
            }
        }
        result += ch;
    }
    return result;
}

// Reordering: Move Chandrabindu before the Kar (visual order)
static std::wstring RearrangeChandrabindu(const std::wstring& input) {
    std::wstring result;
    result.reserve(input.size());
    for (size_t i = 0; i < input.size(); i++) {
        wchar_t ch = input[i];
        if (ch == 0x0981 && !result.empty()) {
            wchar_t last = result.back();
            if (IsBanglaKar(last)) {
                result.pop_back();
                result += ch;
                result += last;
                continue;
            }
        }
        result += ch;
    }
    return result;
}

// Reordering: Move Ref to the end of the cluster
static std::wstring RearrangeRef(const std::wstring& input) {
    std::wstring result;
    result.reserve(input.size());
    for (size_t i = 0; i < input.size(); i++) {
        if (input[i] == 0x09B0 && i + 1 < input.size() && IsHalant(input[i + 1])) {
            size_t start = i;
            i += 2; // Skip র্
            std::wstring cluster;
            while (i < input.size()) {
                if (IsBanglaConsonant(input[i])) {
                    cluster += input[i];
                    if (i + 1 < input.size() && IsHalant(input[i + 1]) && i + 2 < input.size() && IsBanglaConsonant(input[i + 2])) {
                        cluster += input[i + 1]; cluster += input[i + 2]; i += 2;
                    } else break;
                } else break;
            }
            if (!cluster.empty()) {
                result += cluster;
                result += (wchar_t)0x09B0; result += (wchar_t)0x09CD;
                continue;
            } else i = start;
        }
        result += input[i];
    }
    return result;
}

// Mapping Loop: Keep ASCII intact
static std::wstring MapUnicodeToBijoy(const std::wstring& input) {
    std::wstring result;
    result.reserve(input.size() * 2);
    size_t i = 0;
    while (i < input.size()) {
        // Skip English / ASCII characters
        if (input[i] < 128) {
            result += input[i];
            i++;
            continue;
        }
        if (ApplyMap(input, i, result, kConjunctMap, kConjunctMapSize)) continue;
        if (ApplyMap(input, i, result, kKarMap, kKarMapSize)) continue;
        if (ApplyMap(input, i, result, kVowelMap, kVowelMapSize)) continue;
        if (ApplyMap(input, i, result, kConsonantMap, kConsonantMapSize)) continue;
        if (ApplyMap(input, i, result, kDigitMap, kDigitMapSize)) continue;
        if (ApplyMap(input, i, result, kSpecialMap, kSpecialMapSize)) continue;
        result += input[i]; i++;
    }
    return result;
}

std::wstring UnicodeToBijoy(const std::wstring& input) {
    if (input.empty()) return L"";
    std::wstring text = NormalizeUnicode(input);
    text = RearrangePreKars(text);
    text = RearrangeChandrabindu(text);
    text = RearrangeRef(text);
    return MapUnicodeToBijoy(text);
}

// Display encoding handling
void InitBijoyDisplayEncoding(HFONT hBijoyFont) {}
std::wstring BijoyForDisplay(const std::wstring& bijoyText) { return bijoyText; }

// Bijoy to Unicode mapping
static std::wstring MapBijoyToUnicode(const std::wstring& input) {
    std::wstring result;
    size_t i = 0;
    while (i < input.size()) {
        bool matched = false;
        for (size_t m = 0; m < kBijoyToUnicodeMapSize; m++) {
            int len = TryMatch(input, i, kBijoyToUnicodeMap[m].from);
            if (len > 0) { result += kBijoyToUnicodeMap[m].to; i += len; matched = true; break; }
        }
        if (!matched) { result += input[i]; i++; }
    }
    return result;
}

std::wstring BijoyToUnicode(const std::wstring& input) {
    if (input.empty()) return L"";
    std::wstring text = MapBijoyToUnicode(input);
    // Add basic reverse reordering if needed...
    return text;
}
