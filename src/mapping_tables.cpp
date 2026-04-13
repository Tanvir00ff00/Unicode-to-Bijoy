#include "mapping_tables.h"

// Note: Using Unicode characters that correspond to SutonnyMJ ANSI glyphs
// E-kar = ‡ (U+2021), Chandrabindu = { (U+007B), etc.

const MappingEntry kConjunctMap[] = {
    {L"\x0995\x09CD\x09B7\x09CD\x09AE", L"²"},
    {L"\x0995\x09CD\x09B7\x09CD\x09A3", L"¶œ"},
    {L"\x0999\x09CD\x0995\x09CD\x09B7", L"•¶"},
    {L"\x09A8\x09CD\x09A4\x09CD\x09B0", L"š¿"},
    {L"\x09B8\x09CD\x09A4\x09CD\x09B0", L"¯¿"},
    {L"\x09AE\x09CD\x09AA\x09CD\x09B0", L"¤cÖ"},
    {L"\x09A8\x09CD\x09A4\x09CD\x09AC", L"š^"},
    {L"\x09B8\x09CD\x09A4\x09CD\x09AC", L"¯^"},
    {L"\x099A\x09CD\x099B\x09CD\x09AC", L"“Q^"},
    {L"\x099C\x09CD\x099C\x09CD\x09AC", L"¾^"},
    {L"\x0995\x09CD\x0995", L"°"},
    {L"\x0995\x09CD\x099F", L"±"},
    {L"\x0995\x09CD\x09A4", L"³"},
    {L"\x0995\x09CD\x09AE", L"´"},
    {L"\x0995\x09CD\x09B0", L"µ"},
    {L"\x0995\x09CD\x09B7", L"¶"},
    {L"\x0995\x09CD\x09AC", L"K^"},
    {L"\x0997\x09CD\x09A6", L"º"},
    {L"\x0997\x09CD\x09A7", L"»"},
    {L"\x0997\x09CD\x09A8", L"Mœ"},
    {L"\x0997\x09CD\x09AE", L"M¥"},
    {L"\x0997\x09CD\x09B0", L"Mª"},
    {L"\x0999\x09CD\x0995", L"¼"},
    {L"\x0999\x09CD\x0997", L"½"},
    {L"\x099A\x09CD\x099A", L"“P"},
    {L"\x099A\x09CD\x099B", L"“Q"},
    {L"\x099C\x09CD\x099C", L"¾"},
    {L"\x099C\x09CD\x099E", L"Á"},
    {L"\x099E\x09CD\x099A", L"Â"},
    {L"\x099E\x09CD\x099B", L"Ã"},
    {L"\x099E\x09CD\x099C", L"Ä"},
    {L"\x099F\x09CD\x099F", L"Æ"},
    {L"\x09A1\x09CD\x09A1", L"Ç"},
    {L"\x09A3\x09CD\x099F", L"È"},
    {L"\x09A3\x09CD\x09A0", L"É"},
    {L"\x09A3\x09CD\x09A1", L"Ê"},
    {L"\x09A4\x09CD\x09A4", L"Ë"},
    {L"\x09A4\x09CD\x09A5", L"Ì"},
    {L"\x09A4\x09CD\x09AC", L"Z^"},
    {L"\x09A4\x09CD\x09B0", L"Î"},
    {L"\x09A6\x09CD\x09A6", L"Ï"},
    {L"\x09A6\x09CD\x09A7", L"×"},
    {L"\x09A6\x09CD\x09AC", L"Ø"},
    {L"\x09A6\x09CD\x09AE", L"Ù"},
    {L"\x09A8\x09CD\x099F", L"›U"},
    {L"\x09A8\x09CD\x09A0", L"Ú"},
    {L"\x09A8\x09CD\x09A1", L"Û"},
    {L"\x09A8\x09CD\x09A4", L"š"},
    {L"\x09A8\x09CD\x09A6", L"›"},
    {L"\x09A8\x09CD\x09A7", L"œ"},
    {L"\x09A8\x09CD\x09AC", L"b^"},
    {L"\x09AA\x09CD\x09A4", L"ß"},
    {L"\x09AC\x09CD\x09A6", L"ã"},
    {L"\x09AC\x09CD\x09A7", L"ä"},
    {L"\x09AD\x09CD\x09B0", L"å"},
    {L"\x09AE\x09CD\x09AA", L"¤"},
    {L"\x09AE\x09CD\x09AB", L"ç"},
    {L"\x09AE\x09CD\x09AC", L"¥"},
    {L"\x09AE\x09CD\x09AD", L"¦"},
    {L"\x09AE\x09CD\x09AE", L"§"},
    {L"\x09B0\x09CD\x09AF", L"h¨"},
    {L"\x09B0\x09CD", L"©"},
    {L"\x09B2\x09CD\x0995", L"é"},
    {L"\x09B2\x09CD\x099F", L"ë"},
    {L"\x09B2\x09CD\x09AA", L"í"},
    {L"\x09B2\x09CD\x09B2", L"ì"},
    {L"\x09B6\x09CD\x099A", L"ñ"},
    {L"\x09B6\x09CD\x099B", L"ò"},
    {L"\x09B7\x09CD\x099F", L"ó"},
    {L"\x09B7\x09CD\x09A0", L"ô"},
    {L"\x09B7\x09CD\x09A3", L"ò"},
    {L"\x09B8\x09CD\x09A4", L"¯"},
    {L"\x09B8\x09CD\x09A5", L"°"},
    {L"\x09B9\x09CD\x09AE", L"þ"},
    {L"\x0997\x09C1", L"¸"},
    {L"\x09B6\x09C1", L"ï"},
    {L"\x09B9\x09C1", L"û"},
    {L"\x09B9\x09C3", L"ü"},
    {L"\x09CD\x09AF", L"¨"},
    {L"\x09CD\x09B0", L"ª"},
    {L"\x09CD", L"&"},
};
const size_t kConjunctMapSize = sizeof(kConjunctMap) / sizeof(kConjunctMap[0]);

const MappingEntry kVowelMap[] = {
    {L"\x0986", L"Av"}, {L"\x0985", L"A"}, {L"\x0987", L"B"}, {L"\x0988", L"C"},
    {L"\x0989", L"D"}, {L"\x098A", L"E"}, {L"\x098B", L"F"}, {L"\x098F", L"G"},
    {L"\x0990", L"H"}, {L"\x0993", L"I"}, {L"\x0994", L"J"}
};
const size_t kVowelMapSize = sizeof(kVowelMap) / sizeof(kVowelMap[0]);

const MappingEntry kConsonantMap[] = {
    {L"\x0995", L"K"}, {L"\x0996", L"L"}, {L"\x0997", L"M"}, {L"\x0998", L"N"},
    {L"\x0999", L"O"}, {L"\x099A", L"P"}, {L"\x099B", L"Q"}, {L"\x099C", L"R"},
    {L"\x099D", L"S"}, {L"\x099E", L"T"}, {L"\x099F", L"U"}, {L"\x09A0", L"V"},
    {L"\x09A1", L"W"}, {L"\x09A2", L"X"}, {L"\x09A3", L"Y"}, {L"\x09A4", L"Z"},
    {L"\x09A5", L"_"}, {L"\x09A6", L"`"}, {L"\x09A7", L"a"}, {L"\x09A8", L"b"},
    {L"\x09AA", L"c"}, {L"\x09AB", L"d"}, {L"\x09AC", L"e"}, {L"\x09AD", L"f"},
    {L"\x09AE", L"g"}, {L"\x09AF", L"h"}, {L"\x09B0", L"i"}, {L"\x09B2", L"j"},
    {L"\x09B6", L"k"}, {L"\x09B7", L"l"}, {L"\x09B8", L"m"}, {L"\x09B9", L"n"},
    {L"\x09DC", L"o"}, {L"\x09DD", L"p"}, {L"\x09DF", L"q"}, {L"\x09CE", L"r"}
};
const size_t kConsonantMapSize = sizeof(kConsonantMap) / sizeof(kConsonantMap[0]);

const MappingEntry kKarMap[] = {
    {L"\x09BE", L"v"}, {L"\x09BF", L"w"}, {L"\x09C0", L"x"}, {L"\x09C1", L"y"},
    {L"\x09C2", L"~"}, {L"\x09C3", L"„"}, {L"\x09C7", L"‡"}, {L"\x09C8", L"‰"},
    {L"\x09D7", L"Š"}
};
const size_t kKarMapSize = sizeof(kKarMap) / sizeof(kKarMap[0]);

const MappingEntry kDigitMap[] = {
    {L"\x09E6", L"0"}, {L"\x09E7", L"1"}, {L"\x09E8", L"2"}, {L"\x09E9", L"3"},
    {L"\x09EA", L"4"}, {L"\x09EB", L"5"}, {L"\x09EC", L"6"}, {L"\x09ED", L"7"},
    {L"\x09EE", L"8"}, {L"\x09EF", L"9"}
};
const size_t kDigitMapSize = sizeof(kDigitMap) / sizeof(kDigitMap[0]);

const MappingEntry kSpecialMap[] = {
    {L"\x0964", L"|"}, {L"\x0982", L"s"}, {L"\x0983", L"t"}, {L"\x0981", L"{"}
};
const size_t kSpecialMapSize = sizeof(kSpecialMap) / sizeof(kSpecialMap[0]);

const MappingEntry kBijoyToUnicodeMap[] = {
    {L"‡", L"\x09C7"}, {L"{", L"\x0981"}, {L"v", L"\x09BE"}, {L"w", L"\x09BF"}
    // ... rest can be added as needed
};
const size_t kBijoyToUnicodeMapSize = sizeof(kBijoyToUnicodeMap) / sizeof(kBijoyToUnicodeMap[0]);
