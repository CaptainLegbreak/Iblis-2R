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

extern const char g_00000001417320F0[];   // 0x00000001417320F0

struct Object_1413F76B0
{
    Object_1413F76B0();   // 0x00000001413F62F0
    char aData[0x60];
};

struct RefCountBase_1413F76B0
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
    RefCountBase_1413F76B0() : nUses(1), nWeaks(1) {}
};

struct RefCountVtable_1413F76B0 : RefCountBase_1413F76B0
{
    RefCountVtable_1413F76B0() { pVtbl = g_00000001417320F0; }
};

// The reference-count block that holds the object right after its counts (make_shared style).
struct RefCount_1413F76B0 : RefCountVtable_1413F76B0
{
    Object_1413F76B0 tObject;               // 0x10
};

struct SharedPtr_1413F76B0
{
    Object_1413F76B0* pObject;              // 0x00
    RefCount_1413F76B0* pRep;               // 0x08
};

struct Factory_1413F76B0
{
    SharedPtr_1413F76B0 Create();
};

// Creates the object together with its reference counts in one allocation and returns the shared pointer to it.
// 0x00000001413F76B0
SharedPtr_1413F76B0 Factory_1413F76B0::Create()
{
    void* pMemory = GetAllocator()->Alloc(sizeof(RefCount_1413F76B0), 0x10);
    RefCount_1413F76B0* pRep = pMemory ? new (pMemory) RefCount_1413F76B0 : 0;
    SharedPtr_1413F76B0 tResult;
    tResult.pObject = &pRep->tObject;
    tResult.pRep = pRep;
    return tResult;
}
