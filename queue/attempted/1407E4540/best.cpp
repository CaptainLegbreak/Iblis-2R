// 0x00000001407E4540  find a name in an open-addressed table (quadratic probing); the invalid index when absent
unsigned int sub_00000001407E73C0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407E73C0
bool sub_00000001407E6080(void* pName, void* pKey);   // 0x00000001407E6080
extern int g_0000000141D38140; // 0x0000000141D38140
extern const unsigned char g_0000000141D38180; // 0x0000000141D38180

struct Key_1407E4540
{
    const char* pText;      // 0x00
    unsigned int nLength;   // 0x08
};

struct Slot_1407E4540
{
    char aName[0x20];       // 0x00
    unsigned char nState;   // 0x20
    char pad21[7];
};

struct Index_1407E4540
{
    int nIndex;
};

struct Table_1407E4540
{
    Slot_1407E4540* pSlots;     // 0x00
    unsigned int nCapacity;     // 0x08

    Index_1407E4540 sub_00000001407E4540(const Key_1407E4540& tKey);
};

inline Index_1407E4540 Invalid_1407E4540()
{
    Index_1407E4540 tIndex = { g_0000000141D38140 };
    return tIndex;
}

inline Index_1407E4540 Make_1407E4540(unsigned int nIndex)
{
    Index_1407E4540 tIndex = { static_cast<int>(nIndex) };
    return tIndex;
}

inline Index_1407E4540 Probe_1407E4540(Table_1407E4540* pThis, unsigned int nCount, const Key_1407E4540& tKey)
{
    unsigned int nHash = sub_00000001407E73C0(tKey.pText, tKey.nLength, tKey.nLength);
    Slot_1407E4540* pTable = pThis->pSlots;
    unsigned int nMask = nCount - 1;
    unsigned int nIndex = nHash & nMask;
    unsigned int nProbe = 0;
    while (!sub_00000001407E6080(&pTable[nIndex], const_cast<Key_1407E4540*>(&tKey)))
    {
        unsigned char nState = pTable[nIndex].nState;
        if (nState != 0 && nState != g_0000000141D38180)
            return Invalid_1407E4540();
        ++nProbe;
        nIndex = (nIndex + nProbe) & nMask;
    }
    if (pTable[nIndex].nState != 0)
        return Invalid_1407E4540();
    return Make_1407E4540(nIndex);
}

// 0x00000001407E4540
Index_1407E4540 Table_1407E4540::sub_00000001407E4540(const Key_1407E4540& tKey)
{
    unsigned int nCount = nCapacity;
    if (nCount == 0)
        return Invalid_1407E4540();
    return Probe_1407E4540(this, nCount, tKey);
}
