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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct GlobalAllocator_14089C900
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Buffer_14089C900
{
    void* pData;                            // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

struct Element_14089C900
{
    char pad00[0x8];
    Buffer_14089C900 tBuffer;               // 0x8
    char padEnd[0x40 - 0x8 - 0x18];
};
void sub_000000014089C900(Element_14089C900* pFirst, Element_14089C900* pLast);   // 0x000000014089C900

struct Handle_14090BB60
{
    void* pObject;                      // 0x00
    void* pExtra;                       // 0x08
};
void sub_000000014090BB60(Handle_14090BB60* pHandle);   // 0x000000014090BB60

struct Allocator_14089ABC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Allocator_14089ABC0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs legacy source spelling; returns the engine allocator

struct String_14089ABC0
{
    void* pData;                            // 0x00
    long long nLength;                      // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Object_14089ABC0
{
    char pad00[0x8];
    String_14089ABC0 tName;                 // 0x008
    char pad20[0xD8 - 0x20];
    Handle_14090BB60 tHandle;               // 0x0D8
    char padE8[0xF0 - 0xE8];
    String_14089ABC0 tPath;                 // 0x0F0
    char pad108[0x1D0 - 0x108];
    Element_14089C900* pElements;           // 0x1D0
    long long nElements;                    // 0x1D8
    long long nCapacity;                    // 0x1E0   negative: storage not owned
};

// Deleting destructor (no vtable): destroys the 0x40-byte elements at 0x1D0 and frees their storage, releases the
// string at 0xF0, the handle at 0xD8 and the string at 0x8, and frees the object when bit 0 of the flags is set.
// 0x000000014089ABC0
Object_14089ABC0* sub_000000014089ABC0(Object_14089ABC0* pThis, unsigned int nFlags)
{
    sub_000000014089C900(pThis->pElements, pThis->pElements + pThis->nElements);
    if (pThis->nCapacity >= 0)
    {
        if (pThis->pElements)
            reinterpret_cast<GlobalAllocator_14089C900*>(&g_0000000141C1DCD0)->Free(pThis->pElements);
        pThis->pElements = nullptr;
    }
    pThis->tPath.Release();
    sub_000000014090BB60(&pThis->tHandle);
    pThis->tName.Release();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        // the inlined operator delete null test, written unsigned so the earlier member reads do not fold it away
        if (pThis > (Object_14089ABC0*)0)
        {
            pAllocator->Free(pThis);
        }
    }
    return pThis;
}
