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


// The protobuf message 0x14006B7E0 destroys (0x30 bytes): a real polymorphic class, so the compiler stores the
// vptr after the base's fields are cleared.
struct MessageFields_14006ABD0
{
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    int nCachedSize;                    // 0x28
    int nPad2C;                         // 0x2C

    MessageFields_14006ABD0() : p08(0), p10(0), p18(0), p20(0) {}
};

struct Message_000000014006B7E0 : MessageFields_14006ABD0
{
    virtual void Virtual00();   // 0x000000014071E1F0
    virtual void Virtual01();   // 0x0000000140A69840
    virtual void Virtual02();   // 0x000000014071E290
    virtual void Virtual03();   // 0x000000014071E300
    virtual void Virtual04();   // 0x00000001400A8580
    virtual void Virtual05();   // 0x0000000140A698A0
    virtual void Virtual06();   // 0x0000000140A69660
    virtual void Virtual07();   // 0x000000014071E450
    virtual void Virtual08();   // 0x000000014071E8F0
    virtual void Virtual09();   // 0x000000014071E660
    virtual void Virtual10();   // 0x000000014071E7B0
    virtual void Virtual11();   // 0x0000000140711E80
    virtual void Virtual12();   // 0x0000000140713050
    virtual void Virtual13();   // 0x000000014071EA00
    virtual void Virtual14();   // 0x0000000140A69960
    virtual void Virtual15();   // 0x0000000140A69B70
    virtual void Virtual16();   // 0x0000000140712760
    virtual void Virtual17();   // 0x0000000140711E60
    virtual void Virtual18();   // 0x000000014071ECE0

    Message_000000014006B7E0() { nCachedSize = 0; nPad2C = 0; }
    Message_000000014006B7E0(const Message_000000014006B7E0& tFrom);
};

void sub_000000014071EB40(Message_000000014006B7E0* pTo, const Message_000000014006B7E0* pFrom);   // 0x000000014071EB40
void sub_000000014006B7E0(Message_000000014006B7E0* pFirst, Message_000000014006B7E0* pLast);   // 0x000000014006B7E0

inline Message_000000014006B7E0::Message_000000014006B7E0(const Message_000000014006B7E0& tFrom)
{
    sub_000000014071EB40(this, &tFrom);
    nCachedSize = tFrom.nCachedSize;
}

struct MessageVector_14006ABD0
{
    Message_000000014006B7E0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Resize(unsigned long long nNewSize);
};

// Resizes the vector: destroys the messages past the new size, or grows (by half again at least) and default-constructs
// the new ones.
// 0x000000014006ABD0
void MessageVector_14006ABD0::Resize(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        Message_000000014006B7E0* pBegin = pData;
        Message_000000014006B7E0* pFirst = pBegin + nNewSize;
        Message_000000014006B7E0* pLast = pBegin + nSize;
        if (pFirst != pLast)
        {
            sub_000000014006B7E0(pFirst, pLast);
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
        Message_000000014006B7E0* pNew = (Message_000000014006B7E0*)pfnAllocate(pAllocator, nGrown * sizeof(Message_000000014006B7E0), 16);
        Message_000000014006B7E0* pDest = pNew;
        for (Message_000000014006B7E0* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
            new (pDest) Message_000000014006B7E0(*p);
        sub_000000014006B7E0(pData, pData + nSize);
        if (!bNotOwned)
        {
            Message_000000014006B7E0* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
    for (Message_000000014006B7E0* p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
        new (p) Message_000000014006B7E0();
    nSize = nNewSize;
}
