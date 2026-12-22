struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1414E6380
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

struct Element_1414E6380;
void sub_00000001414E6380(Element_1414E6380* pFirst, Element_1414E6380* pLast);   // 0x00000001414E6380

// A vector of 32-byte elements; a negative capacity means the storage is not owned.
struct Vector_1414E4890
{
    Element_1414E6380* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Vector_1414E4890()
    {
        sub_00000001414E6380(pData, (Element_1414E6380*)((char*)pData + nCount * 0x20));
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Shared_1414E4890
{
    void* pObject;                          // 0x00
    RefCount_1414E6380* pRefCount;          // 0x08

    __forceinline ~Shared_1414E4890()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};

struct Object_1414E4890
{
    char unk0x00[0x30];
    Shared_1414E4890 tShared;               // 0x30
    Vector_1414E4890 tElements;             // 0x40
};

// Deleting destructor: destroys the elements and the shared pointer, then frees the object when bit 0 is set.
// 0x00000001414E4890
Object_1414E4890* sub_00000001414E4890(Object_1414E4890* pThis, unsigned int nFlags)
{
    pThis->~Object_1414E4890();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
