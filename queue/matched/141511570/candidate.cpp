struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_141519A40;
struct D2Message141519880Strc;
void* sub_0000000141519880(D2Message141519880Strc* pObject);   // 0x0000000141519880

struct Owner_141511570
{
    char _unk0x00[0x30];
    unsigned int dwFlags;                   // 0x30
    char _unk0x34[0x64];
    Object_141519A40* pObject;              // 0x98
};

// Sets flag 0x2000, creates the 0x48-byte object at +0x98 when there is none yet, and returns it.
// 0x0000000141511570
Object_141519A40* sub_0000000141511570(Owner_141511570* pOwner)
{
    pOwner->dwFlags |= 0x2000;
    if (!pOwner->pObject)
    {
        void* pMemory = GetAllocator()->Alloc(0x48, 0x10);
        pOwner->pObject = pMemory ? ((Object_141519A40*)sub_0000000141519880((D2Message141519880Strc*)pMemory)) : nullptr;
    }
    return pOwner->pObject;
}
