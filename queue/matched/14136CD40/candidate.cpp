typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

extern const char g_0000000141645AF8[];   // 0x0000000141645AF8

struct Object_14136CD40
{
    Object_14136CD40();   // 0x000000014136BD80
    char aData[0x48];
};

struct RefCountBase_14136CD40
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
    RefCountBase_14136CD40() : nUses(1), nWeaks(1) {}
};

struct RefCountVtable_14136CD40 : RefCountBase_14136CD40
{
    RefCountVtable_14136CD40() { pVtbl = g_0000000141645AF8; }
};

// The reference-count block that holds the object right after its counts (make_shared style).
struct RefCount_14136CD40 : RefCountVtable_14136CD40
{
    Object_14136CD40 tObject;               // 0x10
};

struct SharedPtr_14136CD40
{
    Object_14136CD40* pObject;              // 0x00
    RefCount_14136CD40* pRep;               // 0x08
};

struct Factory_14136CD40
{
    SharedPtr_14136CD40 Create();
};

// Creates the object together with its reference counts in one allocation and returns the shared pointer to it.
// 0x000000014136CD40
SharedPtr_14136CD40 Factory_14136CD40::Create()
{
    void* pMemory = GetAllocator()->Alloc(sizeof(RefCount_14136CD40), 0x10);
    RefCount_14136CD40* pRep = pMemory ? new (pMemory) RefCount_14136CD40 : 0;
    SharedPtr_14136CD40 tResult;
    tResult.pObject = &pRep->tObject;
    tResult.pRep = pRep;
    return tResult;
}
