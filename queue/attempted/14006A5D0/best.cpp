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

extern const char g_0000000141749538[];   // 0x0000000141749538

// The protobuf message 0x14006B660 destroys (0x40 bytes).
struct Message_14006B660
{
    const void* pVtbl;                  // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    int nCachedSize;                    // 0x38
    int nPad3C;                         // 0x3C

    Message_14006B660()
        : pVtbl(g_0000000141749538), p08(0), p10(0), p18(0), p20(0), p28(0), p30(0), nCachedSize(0), nPad3C(0)
    {
    }
    Message_14006B660(const Message_14006B660& tFrom);
};

void sub_00000001407199F0(Message_14006B660* pTo, const Message_14006B660* pFrom);   // 0x00000001407199F0
void sub_000000014006B660(Message_14006B660* pFirst, Message_14006B660* pLast);   // 0x000000014006B660

inline Message_14006B660::Message_14006B660(const Message_14006B660& tFrom)
    : pVtbl(g_0000000141749538), p08(0), p10(0), p18(0), p20(0), p28(0), p30(0)
{
    sub_00000001407199F0(this, &tFrom);
    nCachedSize = tFrom.nCachedSize;
}

struct MessageVector_14006A5D0
{
    Message_14006B660* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x000000014006A5D0
void MessageVector_14006A5D0::Resize(unsigned long long nNewSize)
{
    Message_14006B660* pBegin = pData;
    if (nNewSize < nSize)
    {
        Message_14006B660* pFirst = pBegin + nNewSize;
        Message_14006B660* pLast = pBegin + nSize;
        if (pFirst != pLast)
        {
            sub_000000014006B660(pFirst, pLast);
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
        Message_14006B660* pNew = (Message_14006B660*)pfnAllocate(pAllocator, nGrown * sizeof(Message_14006B660), 16);
        Message_14006B660* pDest = pNew;
        for (Message_14006B660* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_14006B660(*p);
        sub_000000014006B660(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_14006B660* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_14006B660* p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_14006B660();
    nSize = nNewSize;
}
