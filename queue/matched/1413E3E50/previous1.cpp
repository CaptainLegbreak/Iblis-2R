// Ported by tools/clone_port.py from the verified 0x00000001413EFEE0 (Factory_1413EFEE0::Create): the same code once relocations are masked.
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
void* sub_00000001413D5190(void* pMemory);   // 0x00000001413D5190
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_1413EFEE0
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    unsigned char aStorage[0x48]; // 0x10

    RefCountObj_1413EFEE0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        sub_00000001413D5190(aStorage);
    }
};

struct SharedPtr_1413EFEE0
{
    void* pObject;
    RefCountObj_1413EFEE0* pRep;
};

struct Factory_1413EFEE0
{
    SharedPtr_1413EFEE0 sub_00000001413E3E50();
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x00000001413E3E50
SharedPtr_1413EFEE0 Factory_1413EFEE0::sub_00000001413E3E50()
{
    void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
    RefCountObj_1413EFEE0* pRep = new (pMemory) RefCountObj_1413EFEE0;
    SharedPtr_1413EFEE0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = pRep->aStorage;
    return tResult;
}
