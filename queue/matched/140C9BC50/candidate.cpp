// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const char g_00000001416AF7B0[];   // 0x00000001416AF7B0
extern const char g_00000001416AF8C8[];   // 0x00000001416AF8C8
struct Base_140C9BC50
{
    const void* pVtbl;                      // 0x00
    bool b08;
    unsigned long long n10;
    unsigned long long n18;
    unsigned long long n20;
    bool b28;
    unsigned long long n30;
    unsigned long long n38;

    __forceinline Base_140C9BC50(const Base_140C9BC50& o) : pVtbl(g_00000001416AF7B0), b08(o.b08), n10(o.n10), n18(o.n18), n20(o.n20), b28(o.b28), n30(o.n30), n38(o.n38) {}
};
struct Entry_140C9BC50 : Base_140C9BC50
{
    unsigned long long n40;
    bool b48;
    int n4C;
    bool b50;

    __forceinline Entry_140C9BC50(const Entry_140C9BC50& o) : Base_140C9BC50(o)
    {
        pVtbl = g_00000001416AF8C8;
        n40 = o.n40;
        b48 = o.b48;
        n4C = o.n4C;
        b50 = o.b50;
    }
    __forceinline ~Entry_140C9BC50() { (*(void (***)(Entry_140C9BC50*, unsigned int))this)[0](this, 0); }
};
Entry_140C9BC50* sub_0000000140C9C4A0(const Entry_140C9BC50* pFirst, const Entry_140C9BC50* pLast, Entry_140C9BC50* pDest);   // 0x0000000140C9C4A0

struct Vector_140C9BC50
{
    Entry_140C9BC50* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_140C9BC50& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_140C9BC50* pNew = (Entry_140C9BC50*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140C9BC50), 0x10);
            sub_0000000140C9C4A0(pData, pData + nSize, pNew);
            Entry_140C9BC50* pEnd = pData + nSize;
            for (Entry_140C9BC50* p = pData; p != pEnd; ++p)
                p->~Entry_140C9BC50();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_140C9BC50& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x0000000140C9BC50
void Vector_140C9BC50::PushBack(const Entry_140C9BC50& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140C9BC50* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_140C9BC50((*this)[nIndex]);
    else
        new (pTo) Entry_140C9BC50(tValue);
    ++nSize;
}
