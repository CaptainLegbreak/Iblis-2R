// iblis: eh:sc
// Scalar deleting destructor: frees every pointer the list at +0x78 holds through the object's allocator, destroys the
// list and the owned buffer at +0x60, then the base (its three lists), and frees the object when asked.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        _ReadWriteBarrier();
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Member_140B3DC00
{
    void* p0;
    void** pData;                           // 0x08
    unsigned int nCount;                    // 0x10
    unsigned int n14;
    ~Member_140B3DC00() noexcept;           // 0x0000000140B1B2C0
};

struct Buffer_140B3B5D0
{
    IAllocator* pAllocator;
    void* pMemory;
    ~Buffer_140B3B5D0() noexcept { pAllocator->Free(pMemory); }
};

extern const char g_00000001417765B0[];   // 0x00000001417765B0
extern const char g_0000000141777FE8[];   // 0x0000000141777FE8

struct Base_140B3B5D0
{
    const void* pVtbl;                      // 0x00
    IAllocator* pAllocator;                 // 0x08
    Member_140B3DC00 tFirst;                // 0x10
    Member_140B3DC00 tSecond;               // 0x28
    Member_140B3DC00 tThird;                // 0x40
    ~Base_140B3B5D0() noexcept { pVtbl = g_00000001417765B0; }
};

struct Object_140B3B5D0 : Base_140B3B5D0
{
    char pad58[8];
    Buffer_140B3B5D0 tBuffer;               // 0x60
    char pad70[8];
    Member_140B3DC00 tList;                 // 0x78
    ~Object_140B3B5D0() noexcept
    {
        pVtbl = g_0000000141777FE8;
        for (void **p = tList.pData, **pEnd = p + tList.nCount; p != pEnd; ++p)
            pAllocator->Free(*p);
    }
};

// 0x0000000140B3B5D0
Object_140B3B5D0* sub_0000000140B3B5D0(Object_140B3B5D0* pObject, unsigned int nFlags) noexcept
{
    pObject->~Object_140B3B5D0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
