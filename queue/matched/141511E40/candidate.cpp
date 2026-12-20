// Ported by tools/clone_port.py from the verified 0x0000000141522020 (sub_0000000141522020): the same code once relocations are masked.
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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Element_140746DE0
{
    virtual void Destroy(unsigned int nFlags);
};

struct Array_140746DE0
{
    Element_140746DE0** ppData;             // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
    ~Array_140746DE0();                     // 0x0000000140746DE0
};

extern const char g_0000000141820928[];   // 0x0000000141820928
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Object_141522020
{
    const void* pVtbl;                      // 0x00
    void* pBuffer;                          // 0x08
    char _unk0x10[8];
    long long nCapacity;                    // 0x18, negative when the buffer is not owned
    char _unk0x20[0x58];
    Array_140746DE0 tChildren;              // 0x78
};

void sub_0000000141511EE0(Object_141522020* pObject);   // 0x0000000141511EE0

// Scalar deleting destructor: releases the children and the owned buffer, then frees the object when asked.
// 0x0000000141511E40
Object_141522020* sub_0000000141511E40(Object_141522020* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141820928;
    sub_0000000141511EE0(pObject);
    pObject->tChildren.~Array_140746DE0();
    if (pObject->nCapacity >= 0)
    {
        void* pBuffer = pObject->pBuffer;
        sub_0000000140BB4BD0()->Free(pBuffer);
    }
    pObject->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        pAllocator->Free(pObject);
    }
    return pObject;
}
