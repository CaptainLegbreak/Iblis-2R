extern int g_0000000141D38140;   // 0x0000000141D38140

// Packed descriptor word: a 2-bit kind and a 3-bit format.
struct Desc_141061ED0
{
    unsigned int nKind : 2;
    unsigned int nFormat : 3;
    unsigned int nRest : 27;
};

struct Offset_141061ED0
{
    unsigned int nOffset;           // 0x00
    int nStride;                    // 0x04
};

// Descriptors kept inline, or on the heap once the size is negative.
struct DescList_141061ED0
{
    int nSize;                      // 0x00
    Desc_141061ED0* pHeap;          // 0x08
    const Desc_141061ED0* Data() const
    {
        if (nSize < 0)
            return pHeap;
        return reinterpret_cast<const Desc_141061ED0*>((reinterpret_cast<unsigned long long>(this) + 8 + 3) & ~3ull);
    }
};

void sub_00000001410CC2F0(const DescList_141061ED0* pList, Offset_141061ED0* pResult);   // 0x00000001410CC2F0

struct View_141061ED0
{
    unsigned char* pData;           // 0x00
    unsigned int nCount;            // 0x08
    int nStride;                    // 0x0C
};

struct Buffer_141061ED0
{
    unsigned long long nTaggedBase; // 0x00 (low 4 bits are flags)
    DescList_141061ED0 tDescs;      // 0x08
    char unk0x18[0x34 - 0x18];
    unsigned int nCount;            // 0x34
    char unk0x38[4];
    unsigned char nFlags;           // 0x3C

    View_141061ED0 GetView() const;
};

// Returns the element view when the buffer is mapped and its first descriptor is a kind-2, format-7 entry.
// 0x0000000141061ED0
View_141061ED0 Buffer_141061ED0::GetView() const
{
    View_141061ED0 tView;
    if (!(nFlags & 2) || !g_0000000141D38140)
    {
        tView.pData = 0;
        tView.nCount = 0;
        tView.nStride = 0;
        return tView;
    }
    unsigned char* pData = 0;
    int nStride = 0;
    unsigned int n = nCount;
    if (n)
    {
        const Desc_141061ED0* pDesc = tDescs.Data();
        if (pDesc->nKind == 2 && pDesc->nFormat == 7)
        {
            Offset_141061ED0 tOffset;
            sub_00000001410CC2F0(&tDescs, &tOffset);
            nStride = tOffset.nStride;
            pData = reinterpret_cast<unsigned char*>(nTaggedBase & ~0xFull) + tOffset.nOffset;
        }
        else
            n = 0;
    }
    tView.nStride = nStride;
    tView.pData = pData;
    tView.nCount = n;
    return tView;
}
