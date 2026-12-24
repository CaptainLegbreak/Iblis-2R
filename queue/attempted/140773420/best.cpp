// 0x0000000140773420  find a name in an open-addressed table (quadratic probing); the invalid index when absent
unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0
bool sub_0000000140774F60(void* pName, void* pKey);   // 0x0000000140774F60
extern int g_0000000141C48F60; // 0x0000000141C48F60
extern const unsigned char g_0000000141C48FA0; // 0x0000000141C48FA0

struct Key_140773420
{
    const char* pText;      // 0x00
    unsigned int nLength;   // 0x08
};

struct Slot_140773420
{
    char aName[0x20];       // 0x00
    unsigned char nState;   // 0x20
    char pad21[7];
};

struct Index_140773420
{
    int nIndex;
};

struct Table_140773420
{
    Slot_140773420* pSlots;     // 0x00
    unsigned int nCapacity;     // 0x08

    Index_140773420 sub_0000000140773420(const Key_140773420& tKey);
};

inline Index_140773420 Invalid_140773420()
{
    Index_140773420 tIndex = { g_0000000141C48F60 };
    return tIndex;
}

inline Index_140773420 Make_140773420(unsigned int nIndex)
{
    Index_140773420 tIndex = { static_cast<int>(nIndex) };
    return tIndex;
}

inline Index_140773420 Probe_140773420(Table_140773420* pThis, unsigned int nCount, const Key_140773420& tKey)
{
    unsigned int nHash = sub_00000001407762A0(tKey.pText, tKey.nLength, tKey.nLength);
    Slot_140773420* pTable = pThis->pSlots;
    unsigned int nMask = nCount - 1;
    unsigned int nIndex = nHash & nMask;
    unsigned int nProbe = 0;
    while (!sub_0000000140774F60(&pTable[nIndex], const_cast<Key_140773420*>(&tKey)))
    {
        unsigned char nState = pTable[nIndex].nState;
        if (nState != 0 && nState != g_0000000141C48FA0)
            return Invalid_140773420();
        ++nProbe;
        nIndex = (nIndex + nProbe) & nMask;
    }
    if (pTable[nIndex].nState != 0)
        return Invalid_140773420();
    return Make_140773420(nIndex);
}

// 0x0000000140773420
Index_140773420 Table_140773420::sub_0000000140773420(const Key_140773420& tKey)
{
    unsigned int nCount = nCapacity;
    if (nCount == 0)
        return Invalid_140773420();
    return Probe_140773420(this, nCount, tKey);
}
