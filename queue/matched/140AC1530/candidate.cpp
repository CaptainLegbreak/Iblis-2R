// Checks the columns of a manifest header against the list of known columns: marks each column with its number in
// that list, and fails with a log line when a required column is missing.

typedef bool (*ParseField_140AC13C0)(const char* szValue, unsigned long long nLength, void* pDest);

struct FieldDesc_140AC13C0
{
    const char* szName;                     // 0x00
    char pad08[0x10];
    unsigned long long nOffset;             // 0x18
    char pad20[8];
    ParseField_140AC13C0 pfnParse;          // 0x28
    char pad30[8];
    unsigned char nFlags;                   // 0x38: 1 = may be left out
    char pad39[3];
    unsigned char nType;                    // 0x3C
    char pad3D[0xB];
};

struct Column_140AC1530
{
    const char* szName;                     // 0x00
    char _unk0x08[0x8];
    int nKnown;                             // 0x10: index into the known columns, or -1
};

struct ColumnList_140AC1530
{
    char _unk0x00[0x8];
    Column_140AC1530* pColumns;             // 0x08
    unsigned int nColumns;                  // 0x10

    unsigned int Size() const { return nColumns; }
    Column_140AC1530& operator[](unsigned int nIndex) { return pColumns[nIndex]; }
};

struct Header_140AC1530
{
    char _unk0x00[0x10];
    ColumnList_140AC1530 columns;           // 0x10
};

extern const FieldDesc_140AC13C0 g_000000014168AD00[];    // 0x000000014168AD00

void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

inline int CharValue(int nChar)
{
    return nChar;
}

inline int StringCompare(const unsigned char* szLeft, const unsigned char* szRight)
{
    for (;;)
    {
        const int nLeftChar = *szLeft;
        ++szLeft;
        const int nLeft = CharValue(nLeftChar);
        const int nRightChar = *szRight;
        ++szRight;
        const int nRight = CharValue(nRightChar);
        if (nLeft == 0 || nLeft != nRight)
            return nLeft - nRight;
    }
}

// 0x0000000140AC1530
bool sub_0000000140AC1530(Header_140AC1530* pHeader)
{
    bool bFound[1] = {};
    for (unsigned int i = 0; i < pHeader->columns.Size(); ++i)
    {
        Column_140AC1530& column = pHeader->columns[i];
        bool bKnown = false;
        for (unsigned int k = 0; k < 1; ++k)
        {
            if (!StringCompare((const unsigned char*)g_000000014168AD00[k].szName, (const unsigned char*)column.szName))
            {
                column.nKnown = k;
                bFound[k] = true;
                bKnown = true;
                break;
            }
        }
        if (!bKnown)
            column.nKnown = -1;
    }
    for (unsigned int k = 0; k < 1; ++k)
    {
        if (!bFound[k] && !(g_000000014168AD00[k].nFlags & 1))
        {
            sub_0000000140B57020("tact", 4, "<>", 0, "Required column is missing: %s", g_000000014168AD00[k].szName);
            return false;
        }
    }
    return true;
}
