struct Info_14094DBE0
{
    unsigned long long nValue;      // 0x00
    unsigned int nExtra;            // 0x08
};

struct Desc_14094DBE0
{
    char pad00[0x10];
    unsigned long long nValue;      // 0x10
    unsigned int nExtra;            // 0x18
    char pad1C[0x08];
    unsigned char nFlags;           // 0x24
    unsigned char nFlags2;          // 0x25
};

struct Element_14094DBE0
{
    char pad00[0x48];
    unsigned char bPresent;         // 0x48
    char pad49[0x07];
};

struct ElementArray_14094DBE0
{
    Element_14094DBE0* pData;       // 0x00
    unsigned int nCount;            // 0x08
};

struct Binding_14094DBE0
{
    unsigned int nFlags;
    unsigned int nIndex;
};

struct BindingArray_14094DBE0
{
    Binding_14094DBE0* pData;       // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

struct Output_14094DBE0
{
    unsigned int nFlags;            // 0x00
    Info_14094DBE0 tInfo;           // 0x08
    BindingArray_14094DBE0 tBindings;   // 0x18
    char pad28[0x21];
    unsigned char bMasked;          // 0x49
    unsigned char bInitialize;      // 0x4A
};

bool sub_00000001407E61B0(BindingArray_14094DBE0* pArray, unsigned int nCapacity);   // 0x00000001407E61B0
extern int g_0000000141D38140;   // 0x0000000141D38140

inline unsigned int BindingArray_Push_14094DBE0(BindingArray_14094DBE0* pArray)
{
    const unsigned int nCount = pArray->nSize;
    const unsigned int nNewCount = nCount + 1;
    if (nCount >= pArray->nCapacity)
    {
        unsigned int nCapacity;
        if (!nNewCount)
        {
            nCapacity = nNewCount + 8;
        }
        else
        {
            nCapacity = nNewCount + 8 + (nNewCount >> 1);
            if (nCapacity < nNewCount)
                return g_0000000141D38140;
        }
        if (!sub_00000001407E61B0(pArray, nCapacity))
            return g_0000000141D38140;
    }
    pArray->nSize = nNewCount;
    return nCount;
}

// Builds the binding list for a set of elements: each element gets the masked flags (when masking is on) plus bit 0
// when it is present and every element is wanted; bit 0 of the output's flags is cleared when every element was present.
// 0x000000014094DBE0
bool sub_000000014094DBE0(const Desc_14094DBE0* pDesc, const ElementArray_14094DBE0* pElements, Output_14094DBE0* pOut, bool bForceAll)
{
    bool bAll = (pDesc->nFlags & 1) || bForceAll;

    unsigned int nFlags = 3;
    if (pDesc->nFlags & 4)
        nFlags = (pDesc->nFlags & 0x40) ? 0x73 : 0x13;
    if (pDesc->nFlags2 & 1)
        nFlags |= 4;
    if (pDesc->nFlags2 & 2)
        nFlags |= 8;

    bool bMasked = pOut->bMasked;
    if (pOut->bInitialize)
    {
        Info_14094DBE0 tInfo = { pDesc->nValue, pDesc->nExtra };
        pOut->nFlags = nFlags;
        pOut->tInfo = tInfo;
        if (bMasked)
            pOut->nFlags = nFlags & ~0x10E;
    }

    bool bMissing = false;
    nFlags &= 0x10E;
    unsigned int nCount = pElements->nCount;
    if (nCount > pOut->tBindings.nCapacity && !sub_00000001407E61B0(&pOut->tBindings, nCount))
        return false;

    for (unsigned int i = 0; i < nCount; ++i)
    {
        unsigned int nBinding = 0;
        if (bMasked)
            nBinding |= nFlags;
        if (bAll && pElements->pData[i].bPresent)
            nBinding |= 1;
        else
            bMissing = true;

        if (nBinding)
        {
            if (BindingArray_Push_14094DBE0(&pOut->tBindings) == g_0000000141D38140)
                return false;
            pOut->tBindings.pData[pOut->tBindings.nSize - 1].nFlags = nBinding;
            pOut->tBindings.pData[pOut->tBindings.nSize - 1].nIndex = i;
        }
    }

    if (!bMissing)
        pOut->nFlags &= ~1u;
    return true;
}
