struct BitWriter_14075C470;
struct Writer_14075C470
{
    BitWriter_14075C470* pWriter;
    Writer_14075C470(BitWriter_14075C470* pWriterIn) : pWriter(pWriterIn) {}
};
void sub_000000014075C470(Writer_14075C470 pWriter, int nBits, unsigned long long nCount);   // 0x000000014075C470

struct Data_140232FC0
{
    char pad00[0x9C];
    unsigned char nLevel;                   // 0x9C
};

struct Unit_140232FC0
{
    int nType;                              // 0x00
    char pad04[0x0C];
    Data_140232FC0* pData;                  // 0x10
};

struct Flags_140232FC0
{
    char pad00[0x1BD];
    bool bWrite;                            // 0x1BD
};

static inline unsigned char GetLevel_140232FC0(Unit_140232FC0* pUnit)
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
// 0x0000000140232FC0
void sub_0000000140232FC0(Unit_140232FC0* pUnit, BitWriter_14075C470* pWriter, Flags_140232FC0* pFlags)
{
    unsigned int nValue;
    long long nCount;
    if (pFlags->bWrite)
    {
        nCount = 1;
        sub_000000014075C470(pWriter, 1, 1);
        nValue = Clamp(GetLevel_140232FC0(pUnit), 0, 0xFF);
        nCount = 8;
    }
    else
    {
        nValue = 0;
        nCount = 1;
    }
    sub_000000014075C470(pWriter, nValue, (int)nCount);
}
