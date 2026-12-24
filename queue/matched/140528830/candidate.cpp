extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Shared_140528830
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();                 // 0x18
    int nUses;                              // 0x08
    long nRefs;                             // 0x0C
};

struct Ref_140528830
{
    Shared_140528830* p;
    ~Ref_140528830()
    {
        Shared_140528830* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            pShared->Destroy();
    }
};

struct OwnedBuffer_140528830
{
    Buffer tBuffer;
    ~OwnedBuffer_140528830() { FreeBuffer(tBuffer); }
};

struct Element_140528830
{
    OwnedBuffer_140528830 tBuffer;          // 0x00
    char aUnk18[0x120];
    Ref_140528830 tRef;                     // 0x138
};

// Destroys every 0x140-byte element in [pFirst, pLast).
// 0x0000000140528830
void sub_0000000140528830(Element_140528830* pFirst, Element_140528830* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140528830();
}
