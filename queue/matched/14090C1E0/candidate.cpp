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
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct GlobalAllocator_14090DF20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Buffer_14090DF20
{
    void* pData;                            // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

struct Element_14090DF20
{
    char pad00[0x8];
    Buffer_14090DF20 tBuffer;               // 0x8
    char padEnd[0x40 - 0x8 - 0x18];
};
void sub_000000014090DF20(Element_14090DF20* pFirst, Element_14090DF20* pLast);   // 0x000000014090DF20

struct Handle_14097E700
{
    void* pObject;                      // 0x00
    void* pExtra;                       // 0x08
};
void sub_000000014097E700(Handle_14097E700* pHandle);   // 0x000000014097E700

struct Allocator_14090C1E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Allocator_14090C1E0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs legacy source spelling; returns the engine allocator

struct String_14090C1E0
{
    void* pData;                            // 0x00
    long long nLength;                      // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Object_14090C1E0
{
    char pad00[0x8];
    String_14090C1E0 tName;                 // 0x008
    char pad20[0xD8 - 0x20];
    Handle_14097E700 tHandle;               // 0x0D8
    char padE8[0xF0 - 0xE8];
    String_14090C1E0 tPath;                 // 0x0F0
    char pad108[0x1D0 - 0x108];
    Element_14090DF20* pElements;           // 0x1D0
    long long nElements;                    // 0x1D8
    long long nCapacity;                    // 0x1E0   negative: storage not owned
};

// Deleting destructor (no vtable): destroys the 0x40-byte elements at 0x1D0 and frees their storage, releases the
// string at 0xF0, the handle at 0xD8 and the string at 0x8, and frees the object when bit 0 of the flags is set.
// 0x000000014090C1E0
Object_14090C1E0* sub_000000014090C1E0(Object_14090C1E0* pThis, unsigned int nFlags)
{
    sub_000000014090DF20(pThis->pElements, pThis->pElements + pThis->nElements);
    if (pThis->nCapacity >= 0)
    {
        if (pThis->pElements)
            reinterpret_cast<GlobalAllocator_14090DF20*>(&g_0000000141D0CEA0)->Free(pThis->pElements);
        pThis->pElements = nullptr;
    }
    pThis->tPath.Release();
    sub_000000014097E700(&pThis->tHandle);
    pThis->tName.Release();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        // the inlined operator delete null test, written unsigned so the earlier member reads do not fold it away
        if (pThis > (Object_14090C1E0*)0)
        {
            pAllocator->Free(pThis);
        }
    }
    return pThis;
}
