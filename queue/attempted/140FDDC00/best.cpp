extern int g_0000000141C48F60;   // 0x0000000141C48F60

// Packed descriptor word: a 2-bit kind and a 3-bit format.
struct Desc_140FDDC00
{
    unsigned int nKind : 2;
    unsigned int nFormat : 3;
    unsigned int nRest : 27;
};

struct Offset_140FDDC00
{
    unsigned int nOffset;           // 0x00
    int nStride;                    // 0x04
};

// Descriptors kept inline, or on the heap once the size is negative.
struct DescList_140FDDC00
{
    int nSize;                      // 0x00
    Desc_140FDDC00* pHeap;          // 0x08
    const Desc_140FDDC00* Data() const
    {
        if (nSize < 0)
            return pHeap;
        return reinterpret_cast<const Desc_140FDDC00*>((reinterpret_cast<unsigned long long>(this) + 8 + 3) & ~3ull);
    }
};

void sub_0000000141048020(const DescList_140FDDC00* pList, Offset_140FDDC00* pResult);   // 0x0000000141048020

struct View_140FDDC00
{
    unsigned char* pData;           // 0x00
    unsigned int nCount;            // 0x08
    int nStride;                    // 0x0C
};

struct Buffer_140FDDC00
{
    unsigned long long nTaggedBase; // 0x00 (low 4 bits are flags)
    DescList_140FDDC00 tDescs;      // 0x08
    char unk0x18[0x34 - 0x18];
    unsigned int nCount;            // 0x34
    char unk0x38[4];
    unsigned char nFlags;           // 0x3C

    View_140FDDC00 GetView() const;
};

// Returns the element view when the buffer is mapped and its first descriptor is a kind-2, format-7 entry.
// 0x0000000140FDDC00
View_140FDDC00 Buffer_140FDDC00::GetView() const
{
    View_140FDDC00 tView;
    if (!(nFlags & 2) || !g_0000000141C48F60)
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
        const Desc_140FDDC00* pDesc = tDescs.Data();
        if (pDesc->nKind == 2 && pDesc->nFormat == 7)
        {
            Offset_140FDDC00 tOffset;
            sub_0000000141048020(&tDescs, &tOffset);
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
