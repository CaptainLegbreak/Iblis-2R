// Collects the flags of an object and of each of its entries that needs some, as {flags, index} pairs.
struct Entry_14094DF90
{
    unsigned int nFlags;                    // 0x00
    unsigned int nIndex;                    // 0x04
};

struct Array_1407E61B0
{
    Entry_14094DF90* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount);   // 0x00000001407E61B0

extern const unsigned int g_0000000141D38140;   // 0x0000000141D38140

struct Reference_14094DF90
{
    void* pObject;                          // 0x00
    int nValue;                             // 0x08

    Reference_14094DF90() {}
    Reference_14094DF90(void* p, int n) : pObject(p), nValue(n) {}
};

struct Source_14094DF90
{
    char unk0x0[0x10];
    Reference_14094DF90 tReference;         // 0x10
    char unk0x20[0x4];
    unsigned char bFlag0 : 1;               // 0x24
    unsigned char bFlag1 : 1;
    unsigned char bFlag2 : 1;
    unsigned char nFlags3 : 3;
    unsigned char bFlag6 : 1;
    unsigned char bFlag7 : 1;
    unsigned char bFlag8 : 1;               // 0x25
    unsigned char bFlag9 : 1;
};

struct Part_14094DF90
{
    char unk0x0[0x48];
    bool bStatic;                           // 0x48
    char unk0x49[0x7];
};

struct Parts_14094DF90
{
    Part_14094DF90* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
};

struct Target_14094DF90
{
    unsigned int nFlags;                    // 0x00
    Reference_14094DF90 tReference;         // 0x08
    Array_1407E61B0 tEntries;               // 0x18
    char unk0x28[0x21];
    bool bPerPart;                          // 0x49
    bool bWhole;                            // 0x4A
};

inline bool Reserve_14094DF90(Array_1407E61B0* pArray, unsigned int nCapacity)
{
    if (nCapacity > pArray->nCapacity)
        return sub_00000001407E61B0(pArray, nCapacity);
    return true;
}

inline unsigned int Append_14094DF90(Array_1407E61B0* pArray)
{
    unsigned int nIndex = pArray->nSize;
    unsigned int nNew = nIndex + 1;
    if (nIndex >= pArray->nCapacity)
    {
        unsigned int nCapacity;
        if (!nNew)
        {
            nCapacity = nNew + 8;
        }
        else
        {
            nCapacity = nNew + 8 + (nNew >> 1);
            if (nCapacity < nNew)
                return g_0000000141D38140;
        }
        if (!sub_00000001407E61B0(pArray, nCapacity))
            return g_0000000141D38140;
    }
    pArray->nSize = nNew;
    return nIndex;
}

inline Entry_14094DF90& Last_14094DF90(Array_1407E61B0* pArray)
{
    return pArray->pData[pArray->nSize - 1];
}

// 0x000000014094DF90
bool sub_000000014094DF90(const Source_14094DF90* pSource, const Parts_14094DF90* pParts, Target_14094DF90* pTarget, bool bStatic)
{
    bool bSkipStatic = pSource->bFlag0 || bStatic;
    unsigned int nFlags = 3;
    if (pSource->bFlag2)
    {
        nFlags = 0x13;
        if (pSource->bFlag6)
            nFlags = 0x73;
    }
    if (pSource->bFlag8)
        nFlags |= 4;
    if (pSource->bFlag9)
        nFlags |= 8;
    if (pSource->bFlag7)
        nFlags |= 0x180;
    bool bPerPart = pTarget->bPerPart;
    if (pTarget->bWhole)
    {
        pTarget->nFlags = nFlags;
        pTarget->tReference = Reference_14094DF90(pSource->tReference.pObject, pSource->tReference.nValue);
        if (bPerPart)
            pTarget->nFlags &= ~0x10Eu;
    }
    unsigned int nCount = pParts->nCount;
    bool bAny = false;
    nFlags &= 0x10E;
    if (nCount > pTarget->tEntries.nCapacity && !sub_00000001407E61B0(&pTarget->tEntries, nCount))
        return false;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        unsigned int nPart = 0;
        if (bPerPart)
            nPart = nPart | nFlags;
        if (bSkipStatic && pParts->pData[i].bStatic)
            nPart |= 1;
        else
            bAny = true;
        if (nPart)
        {
            if (Append_14094DF90(&pTarget->tEntries) == g_0000000141D38140)
                return false;
            Last_14094DF90(&pTarget->tEntries).nFlags = nPart;
            Last_14094DF90(&pTarget->tEntries).nIndex = i;
        }
    }
    if (!bAny)
        pTarget->nFlags &= ~1u;
    return true;
}
