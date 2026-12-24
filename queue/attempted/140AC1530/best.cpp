void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

// A column the table needs: its name and whether it may be missing.
struct ColumnSpec_140AC1530
{
    const char* pName;                      // 0x00
    char pad08[0x30];
    unsigned char nFlags;                   // 0x38: bit 0 = optional
};
extern const ColumnSpec_140AC1530 g_000000014168AD00;   // 0x000000014168AD00

struct Column_140AC1530
{
    const char* pName;                      // 0x00
    char pad08[8];
    int nIndex;                             // 0x10
    int nPad;
};
struct Header_140AC1530
{
    char pad0[0x18];
    Column_140AC1530* pColumns;             // 0x18
    unsigned int nColumns;                  // 0x20
};

inline bool SameName_140AC1530(const char* szLeft, const char* szRight)
{
    const unsigned char* pLeft = (const unsigned char*)szLeft;
    const unsigned char* pRight = (const unsigned char*)szRight;
    unsigned int a = *pLeft++;
    unsigned int b = *pRight++;
    while (a) {
        if (a != b)
            return false;
        a = *pLeft++;
        b = *pRight++;
    }
    return a == b;
}

// Binds the required column by name: matching columns get index 0, the others -1; logs when it is missing.
// 0x0000000140AC1530
bool sub_0000000140AC1530(Header_140AC1530* pHeader)
{
    bool bFound = false;
    for (unsigned int i = 0; i < pHeader->nColumns; ++i) {
        Column_140AC1530& tColumn = pHeader->pColumns[i];
        if (SameName_140AC1530(g_000000014168AD00.pName, tColumn.pName)) {
            bFound = true;
            tColumn.nIndex = 0;
        } else {
            tColumn.nIndex = -1;
        }
    }
    if (bFound || (g_000000014168AD00.nFlags & 1))
        return true;
    sub_0000000140B57020("tact", 4, "<>", 0, "Required column is missing: %s", g_000000014168AD00.pName);
    return false;
}
