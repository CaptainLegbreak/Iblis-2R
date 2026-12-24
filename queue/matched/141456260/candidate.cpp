struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_141457D50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long nUses;    // 0x08
    long nWeaks;   // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nOld = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nOld - 1 == 0)
                DeleteThis();
        }
    }
};

struct Element_141457D50;
void sub_0000000141457D50(Element_141457D50* pFirst, Element_141457D50* pLast);   // 0x0000000141457D50

// A vector of 32-byte elements; a negative capacity means the storage is not owned.
struct Vector_141456260
{
    Element_141457D50* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_141456260()
    {
        sub_0000000141457D50(pData, (Element_141457D50*)((char*)pData + nCount * 0x20));
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Shared_141456260
{
    void* pObject;                          // 0x00
    RefCount_141457D50* pRefCount;          // 0x08

    __forceinline ~Shared_141456260()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};

struct Object_141456260
{
    char unk0x00[0x30];
    Shared_141456260 tShared;               // 0x30
    Vector_141456260 tElements;             // 0x40
};

// Deleting destructor: destroys the elements and the shared pointer, then frees the object when bit 0 is set.
// 0x0000000141456260
Object_141456260* sub_0000000141456260(Object_141456260* pThis, unsigned int nFlags)
{
    pThis->~Object_141456260();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
