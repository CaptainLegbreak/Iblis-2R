struct BitWriter_1407CD3B0;
struct Writer_1407CD3B0
{
    BitWriter_1407CD3B0* pWriter;
    Writer_1407CD3B0(BitWriter_1407CD3B0* pWriterIn) : pWriter(pWriterIn) {}
};
void sub_00000001407CD3B0(Writer_1407CD3B0 pWriter, int nBits, unsigned long long nCount);   // 0x00000001407CD3B0

struct Data_140279D60
{
    char pad00[0x9C];
    unsigned char nLevel;                   // 0x9C
};

struct Unit_140279D60
{
    int nType;                              // 0x00
    char pad04[0x0C];
    Data_140279D60* pData;                  // 0x10
};

struct Flags_140279D60
{
    char pad00[0x1BD];
    bool bWrite;                            // 0x1BD
};

static inline unsigned char GetLevel_140279D60(Unit_140279D60* pUnit)
{
    if (pUnit && pUnit->nType == 4)
    {
        auto* pData = pUnit->pData;
        return pData ? pData->nLevel : 0;
    }
    return 0;
}

inline unsigned int Clamp(unsigned int n, unsigned int nMin, unsigned int nMax) { n = n > nMin ? n : nMin; return n < nMax ? n : nMax; }
// Writes a presence bit, then (when present) the unit's level clamped to 0..255 in 8 bits.
// 0x0000000140279D60
void sub_0000000140279D60(Unit_140279D60* pUnit, BitWriter_1407CD3B0* pWriter, Flags_140279D60* pFlags)
{
    unsigned int nValue;
    long long nCount;
    if (pFlags->bWrite)
    {
        nCount = 1;
        sub_00000001407CD3B0(pWriter, 1, 1);
        nValue = Clamp(GetLevel_140279D60(pUnit), 0, 0xFF);
        nCount = 8;
    }
    else
    {
        nValue = 0;
        nCount = 1;
    }
    sub_00000001407CD3B0(pWriter, nValue, (int)nCount);
}
