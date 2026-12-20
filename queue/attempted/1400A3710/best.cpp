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

extern const char g_000000014174C1A0[];   // 0x000000014174C1A0

// The protobuf message 0x14072BD90 destroys (0x48 bytes).
struct Message_14072BD90
{
    const void* pVtbl;                  // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    void* p38;                          // 0x38
    int nCachedSize;                    // 0x40
    int nPad44;                         // 0x44

    Message_14072BD90()
    {
        nCachedSize = 0;
        nPad44 = 0;
        pVtbl = g_000000014174C1A0;
        p08 = 0; p10 = 0; p18 = 0; p20 = 0; p28 = 0; p30 = 0; p38 = 0;
    }
    Message_14072BD90(const Message_14072BD90& tFrom);
};

void sub_000000014072C800(Message_14072BD90* pTo, const Message_14072BD90* pFrom);   // 0x000000014072C800
void sub_000000014072BD90(Message_14072BD90* pFirst, Message_14072BD90* pLast);   // 0x000000014072BD90

inline Message_14072BD90::Message_14072BD90(const Message_14072BD90& tFrom)
    : pVtbl(g_000000014174C1A0), p08(0), p10(0), p18(0), p20(0), p28(0), p30(0), p38(0)
{
    sub_000000014072C800(this, &tFrom);
    nCachedSize = tFrom.nCachedSize;
}

struct MessageVector_1400A3710
{
    Message_14072BD90* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x00000001400A3710
void MessageVector_1400A3710::Resize(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        Message_14072BD90* pFirst = pData + nNewSize;
        Message_14072BD90* pLast = pData + nSize;
        if (pFirst != pLast)
        {
            sub_000000014072BD90(pFirst, pLast);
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
        Message_14072BD90* pNew = (Message_14072BD90*)pfnAllocate(pAllocator, nGrown * sizeof(Message_14072BD90), 16);
        Message_14072BD90* pDest = pNew;
        for (Message_14072BD90* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_14072BD90(*p);
        sub_000000014072BD90(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_14072BD90* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_14072BD90* p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_14072BD90();
    nSize = nNewSize;
}
