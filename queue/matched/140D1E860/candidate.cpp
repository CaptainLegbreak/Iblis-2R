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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_000000014179CD28[];   // 0x000000014179CD28
extern const char g_000000014179CDF8[];   // 0x000000014179CDF8
struct Base_140D1E860
{
    const void* pVtbl;                      // 0x00
    bool b08;
    unsigned long long n10;
    unsigned long long n18;
    unsigned long long n20;
    bool b28;
    unsigned long long n30;
    unsigned long long n38;

    __forceinline Base_140D1E860(const Base_140D1E860& o) : pVtbl(g_000000014179CD28), b08(o.b08), n10(o.n10), n18(o.n18), n20(o.n20), b28(o.b28), n30(o.n30), n38(o.n38) {}
};
struct Entry_140D1E860 : Base_140D1E860
{
    unsigned long long n40;
    bool b48;
    int n4C;
    bool b50;

    __forceinline Entry_140D1E860(const Entry_140D1E860& o) : Base_140D1E860(o)
    {
        pVtbl = g_000000014179CDF8;
        n40 = o.n40;
        b48 = o.b48;
        n4C = o.n4C;
        b50 = o.b50;
    }
    __forceinline ~Entry_140D1E860() { (*(void (***)(Entry_140D1E860*, unsigned int))this)[0](this, 0); }
};
Entry_140D1E860* sub_0000000140D1F0B0(const Entry_140D1E860* pFirst, const Entry_140D1E860* pLast, Entry_140D1E860* pDest);   // 0x0000000140D1F0B0

struct Vector_140D1E860
{
    Entry_140D1E860* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_140D1E860& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_140D1E860* pNew = (Entry_140D1E860*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140D1E860), 0x10);
            sub_0000000140D1F0B0(pData, pData + nSize, pNew);
            Entry_140D1E860* pEnd = pData + nSize;
            for (Entry_140D1E860* p = pData; p != pEnd; ++p)
                p->~Entry_140D1E860();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_140D1E860& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x0000000140D1E860
void Vector_140D1E860::PushBack(const Entry_140D1E860& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140D1E860* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_140D1E860((*this)[nIndex]);
    else
        new (pTo) Entry_140D1E860(tValue);
    ++nSize;
}
