// Scalar deleting destructor: deletes the two objects it owns.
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

extern const char g_00000001416C2AB8[];   // 0x00000001416C2AB8
extern const char g_00000001416C2CB8[];   // 0x00000001416C2CB8
typedef void (*Free_00000001405A5060)(void* pMemory, int nUnused);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nUnused);   // 0x0000000140771F10
// iblis: differs this unit's own view of the types; same registers and sizes
inline void FreeMemory_140EC5340(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}
struct Child_140EC5340
{
    virtual void Destroy(int nFlags);
};
inline void Delete_140EC5340(Child_140EC5340* pChild)
{
    if (pChild)
    {
        pChild->Destroy(0);
        FreeMemory_140EC5340(pChild);
    }
}

struct Object_140EC5340
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x18];
    Child_140EC5340* pFirst;              // 0x20
    Child_140EC5340* pSecond;             // 0x28
};

// 0x0000000140EC5340
Object_140EC5340* sub_0000000140EC5340(Object_140EC5340* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001416C2AB8;
    Delete_140EC5340(pObject->pFirst);
    Delete_140EC5340(pObject->pSecond);
    pObject->pVtbl = g_00000001416C2CB8;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
