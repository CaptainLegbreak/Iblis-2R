#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_00000001417A5818[];   // 0x00000001417A5818

// The protobuf message 0x140C95810 destroys (0x30 bytes).
struct Message_140C95810
{
    const void* pVtbl;                  // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    int nCachedSize;                    // 0x28
    int nPad2C;                         // 0x2C

    Message_140C95810()
        : pVtbl(g_00000001417A5818), p08(0), p10(0), p18(0), p20(0), nCachedSize(0), nPad2C(0)
    {
    }
    Message_140C95810(const Message_140C95810& tFrom);
};

void sub_0000000140D74250(Message_140C95810* pTo, const Message_140C95810* pFrom);   // 0x0000000140D74250
void sub_0000000140C95810(Message_140C95810* pFirst, Message_140C95810* pLast);   // 0x0000000140C95810

inline Message_140C95810::Message_140C95810(const Message_140C95810& tFrom)
    : pVtbl(g_00000001417A5818), p08(0), p10(0), p18(0), p20(0)
{
    sub_0000000140D74250(this, &tFrom);
    nCachedSize = tFrom.nCachedSize;
}

struct MessageVector_140C948E0
{
    Message_140C95810* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x0000000140C948E0
void MessageVector_140C948E0::Resize(unsigned long long nNewSize)
{
    Message_140C95810* pBegin = pData;
    if (nNewSize < nSize)
    {
        Message_140C95810* pFirst = pBegin + nNewSize;
        Message_140C95810* pLast = pBegin + nSize;
        if (pFirst != pLast)
        {
            sub_0000000140C95810(pFirst, pLast);
            nSize = pFirst - pData;
        }
        return;
    }
    if (nNewSize <= nSize)
        return;
    if (nNewSize > nCapacity)
    {
        unsigned long long nGrown = (nCapacity >> 1) + nCapacity;
        if (nGrown < nNewSize)
            nGrown = nNewSize;
        nCapacity = nGrown;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Message_140C95810* pNew = (Message_140C95810*)pfnAllocate(pAllocator, nGrown * sizeof(Message_140C95810), 16);
        Message_140C95810* pDest = pNew;
        for (Message_140C95810* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_140C95810(*p);
        sub_0000000140C95810(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_140C95810* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_140C95810* p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_140C95810();
    nSize = nNewSize;
}
