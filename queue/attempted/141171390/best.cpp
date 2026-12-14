typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_00000001417CB4D0[];   // 0x00000001417CB4D0

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Field_141171390
{
    void* p;
    Field_141171390() : p(0) {}
};

struct MessageBase_141171390
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    MessageBase_141171390() : pMetadata(0) {}
};

struct Repeated_141171390 : MessageBase_141171390
{
    Field_141171390 tField;                 // 0x10
    int nCachedSize;                        // 0x18
    Repeated_141171390()
    {
        pVtbl = g_00000001417CB4D0;
        memset(&nCachedSize, 0, sizeof(nCachedSize));
    }
};


struct Owner_141171390
{
    char _unk0x00[0x10];
    unsigned int dwFlags;                   // 0x10
    char _unk0x14[0x4C];
    Repeated_141171390* pObject;            // 0x60
};

// Sets flag 0x8000, creates the 0x20-byte object at +0x60 when there is none yet, and returns it.
// 0x0000000141171390
Repeated_141171390* sub_0000000141171390(Owner_141171390* pOwner)
{
    pOwner->dwFlags |= 0x8000;
    if (!pOwner->pObject)
    {
        void* pMemory = GetAllocator()->Alloc(sizeof(Repeated_141171390), 0x10);
        pOwner->pObject = pMemory ? new (pMemory) Repeated_141171390() : 0;
    }
    return pOwner->pObject;
}
