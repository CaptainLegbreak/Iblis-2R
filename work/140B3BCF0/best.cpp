// TACT config required-field check. Copy of the TACT parser style in 140B3BB00.
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Row_140B3BCF0
{
    const char* szName;                     // 0x00
    char pad08[8];
    unsigned int nField;                    // 0x10
    char pad14[4];
};

struct Parser_140B3BCF0
{
    char pad00[0x18];
    Row_140B3BCF0* pRows;                   // 0x18
    unsigned int nRows;                     // 0x20
};

struct FieldDesc_140B3BCF0
{
    const char* szName;                     // 0x00
    char pad08[0x30];
    unsigned char nFlags;                   // 0x38
    char pad39[3];
    unsigned char nType;                    // 0x3C
    char pad3D[0xB];
};

extern FieldDesc_140B3BCF0 g_00000001417780E0[];   // 0x00000001417780E0

// 0x0000000140B3BCF0
bool sub_0000000140B3BCF0(Parser_140B3BCF0* pParser)
{
    FieldDesc_140B3BCF0* pField = g_00000001417780E0;
    unsigned char aPresent[15] = { 0 };
    unsigned int nRow;
    unsigned int j;
    for (nRow = 0; nRow < pParser->nRows; ++nRow)
    {
        Row_140B3BCF0* pRow = &pParser->pRows[nRow];
        const char* szRest = pRow->szName + 1;
        int nFirst = (unsigned char)pRow->szName[0];
        FieldDesc_140B3BCF0* p = pField;
        unsigned int i;
        for (i = 0; i < 0xF; ++i, ++p)
        {
            const char* a = p->szName;
            const char* b = szRest;
            int ca = (unsigned char)*a++;
            int cb = nFirst;
            while (ca != 0 && ca == cb)
            {
                ca = (unsigned char)*a++;
                cb = (unsigned char)*b++;
            }
            if (ca == cb)
                break;
        }
        if (i < 0xF)
            aPresent[i] = 1;
        else
            i = 0xFFFFFFFF;
        pRow->nField = i;
    }
    for (j = 0; j < 0xF; ++j, ++pField)
    {
        if (!aPresent[j] && !(pField->nFlags & 1))
        {
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Required column is missing: %s", pField->szName);
            return false;
        }
    }
    return true;
}
