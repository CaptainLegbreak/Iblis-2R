// Parses one field of a TACT config line into the current (last) record: a field with no data is fine when it is
// optional and logged as missing otherwise; list fields go to 0x140AC1FA0; others use the field's parser and log a
// failure. Returns false only for a logged error.
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

typedef bool (*ParseField_140AC1B40)(const char* szValue, unsigned long long nLength, void* pDest);

struct FieldDesc_140AC1B40
{
    const char* szName;                     // 0x00
    char pad08[0x10];
    unsigned long long nOffset;             // 0x18
    char pad20[8];
    ParseField_140AC1B40 pfnParse;          // 0x28
    char pad30[8];
    unsigned char nFlags;                   // 0x38
    char pad39[3];
    unsigned char nType;                    // 0x3C
    char pad3D[0xB];
};
extern const FieldDesc_140AC1B40 g_000000014168AE20[];   // 0x000000014168AE20

struct Key_140AC1B40
{
    char pad00[0x10];
    unsigned int nField;                    // 0x10
};

struct Parser_140AC1B40
{
    char pad00[0x58];
    unsigned int nLine;                     // 0x58
    char pad5C[0xC];
    char* pRecords;                         // 0x68
    unsigned int nRecords;                  // 0x70
};

bool sub_0000000140AC1FA0(Parser_140AC1B40* pParser, const char* szValue, unsigned int nLength, const FieldDesc_140AC1B40* pField);   // 0x0000000140AC1FA0

// 0x0000000140AC1B40
bool sub_0000000140AC1B40(Parser_140AC1B40* pParser, const char* szValue, unsigned int nLength, const Key_140AC1B40* pKey)
{
    if (pKey->nField == 0xFFFFFFFF)
        return true;
    const FieldDesc_140AC1B40* pField = &g_000000014168AE20[pKey->nField];
    if (!nLength && pField->nType != 3)
    {
        if (pField->nFlags & 1)
            return true;
        sub_0000000140B57020("tact", 4, "<>", 0, "Missing required field data for field '%s' on line %u", pField->szName, pParser->nLine);
        return false;
    }
    if (pField->nFlags & 2)
        return sub_0000000140AC1FA0(pParser, szValue, nLength, pField);
    if (pField->pfnParse(szValue, nLength, pParser->pRecords + (pParser->nRecords - 1) * 0xB0ull + pField->nOffset))
        return true;
    sub_0000000140B57020("tact", 4, "<>", 0, "Failed to parse field data '%s' for field '%s' on line %u", szValue, pField->szName, pParser->nLine);
    return false;
}
