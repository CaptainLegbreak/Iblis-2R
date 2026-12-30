// iblis: std:c++17

// How serious a log line is, a number in a type of its own.
struct LogLevel_140AC1D30
{
    int nValue;                             // 0x00

    __forceinline LogLevel_140AC1D30(int n) : nValue(n) {}
};
void sub_0000000140B57020(const char* szCategory, LogLevel_140AC1D30 tLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
// iblis: differs the level is passed as a small class, which has the same registers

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
    const char* szName;                     // 0x00
    char pad08[0x08];
    unsigned int nField;                    // 0x10
    char pad14[0x04];
};

struct Parser_140AC1D30
{
    char pad00[0x18];
    Key_140AC1B40* pKeys;                   // 0x18
    unsigned int nKeys;                     // 0x20
};
// A byte read ahead of its use.
struct Byte_140AC1D30
{
    int nValue;                             // 0x00
};
// The two texts' order, by their bytes.
__forceinline int Compare(const char* szA, const char* szB)
{
    int nA = (unsigned char)*szA++;
    Byte_140AC1D30 tFirst;
    tFirst.nValue = (unsigned char)*szB++;
    int nB = tFirst.nValue;
    while (nA && nA == nB)
    {
        nA = (unsigned char)*szA++;
        nB = (unsigned char)*szB++;
    }
    return nA - nB;
}
// The number of the field that a column names, or -1.
__forceinline unsigned int FindField(const char* szName)
{
    for (unsigned int i = 0; i < 15; ++i)
    {
        if (Compare(g_000000014168AE20[i].szName, szName) == 0)
            return i;
    }
    return 0xFFFFFFFF;
}

// Finds the field of each column of a TACT table; false when a required one has no column.
// 0x0000000140AC1D30
bool sub_0000000140AC1D30(Parser_140AC1D30* pParser)
{
    bool aFound[15] = {};
    const FieldDesc_140AC1B40* pField = g_000000014168AE20;
    for (unsigned int i = 0; i < pParser->nKeys; ++i)
    {
        Key_140AC1B40& tKey = pParser->pKeys[i];
        const unsigned int nField = FindField(tKey.szName);
        if (nField != 0xFFFFFFFF)
            aFound[nField] = true;
        tKey.nField = nField;
    }
    for (unsigned int i = 0; i < 15; ++i, ++pField)
    {
        if (!aFound[i] && !(pField->nFlags & 1))
        {
            sub_0000000140B57020("tact", 4, "<>", 0, "Required column is missing: %s", pField->szName);
            return false;
        }
    }
    return true;
}
