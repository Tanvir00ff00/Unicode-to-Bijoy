#pragma once
#include <cstddef>

struct MappingEntry {
    const wchar_t* from;
    const wchar_t* to;
};

// Unicode to Bijoy tables
extern const MappingEntry kConjunctMap[];
extern const size_t kConjunctMapSize;

extern const MappingEntry kVowelMap[];
extern const size_t kVowelMapSize;

extern const MappingEntry kConsonantMap[];
extern const size_t kConsonantMapSize;

extern const MappingEntry kKarMap[];
extern const size_t kKarMapSize;

extern const MappingEntry kDigitMap[];
extern const size_t kDigitMapSize;

extern const MappingEntry kSpecialMap[];
extern const size_t kSpecialMapSize;

// Bijoy to Unicode tables
extern const MappingEntry kBijoyToUnicodeMap[];
extern const size_t kBijoyToUnicodeMapSize;
