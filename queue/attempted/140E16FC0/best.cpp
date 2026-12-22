// 0x140E16FC0: lays out a header and its short array in a relative-offset block.
#pragma pack(push, 4)
struct LayoutEntry_140E16FC0
{
    int nType{};
    void* ppTarget{};
    void* ppArray{};
    unsigned long long nOffset{};
    int nCount{};
    int* pCount{};
    unsigned long long nReserved{};
};
#pragma pack(pop)

struct Layout_140E16FC0
{
    unsigned long long nAlign;
    unsigned long long nOffset;
    int nEntries;
    int nPad;
    LayoutEntry_140E16FC0 entries[1];

    void AlignOffset()
    {
        unsigned long long nPadding = nAlign - nOffset % nAlign;
        nOffset = nPadding == nAlign ? nOffset : nOffset + nPadding;
    }

    template <class T>
    void AddObject(T** ppTarget)
    {
        AlignOffset();
        LayoutEntry_140E16FC0& entry = entries[nEntries++];
        entry = LayoutEntry_140E16FC0();
        entry.ppTarget = ppTarget;
        entry.ppArray;
        entry.nOffset = nOffset;
        entry.nCount = -1;
        nOffset += sizeof(T);
        *ppTarget = reinterpret_cast<T*>(entry.nOffset);
    }

    template <class T>
    void AddArray(T** ppArray, int* pCount, int nCount)
    {
        AlignOffset();
        LayoutEntry_140E16FC0& entry = entries[nEntries++];
        entry = LayoutEntry_140E16FC0();
        entry.ppArray = ppArray;
        entry.ppTarget;
        entry.nType;
        entry.nOffset = nOffset;
        entry.pCount = pCount;
        entry.nCount = nCount;
        nOffset += (long long)nCount * sizeof(T);
    }
};

#pragma pack(push, 4)
struct Header_140E16FC0
{
    char pad0[8];
    int nCount;
    short* pData;
};
#pragma pack(pop)

struct Source_140E16FC0
{
    char pad0[0x18];
    int nCount;
};

// 0x0000000140E16FC0
void sub_140E16FC0(Layout_140E16FC0* pLayout, const Source_140E16FC0* pSource, Header_140E16FC0** ppHeader)
{
    pLayout->AddObject(ppHeader);
    Header_140E16FC0* pHeader = *ppHeader;
    pLayout->AddArray(&pHeader->pData, &pHeader->nCount, pSource->nCount * 4);
}
