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
extern const char g_0000000141805778[];   // 0x0000000141805778

// A string with its characters inline while short; the top bit of the capacity word is a flag.
struct String_1413B41E0
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10
    char aInline[0x10];           // 0x18

    String_1413B41E0()
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        aInline[0] = 0;
    }
};

struct Pair_1413B41E0
{
    void* pFirst;
    void* pSecond;

    Pair_1413B41E0() : pFirst(0), pSecond(0) {}
};

struct Object_1413B41E0
{
    const void* pVtbl;            // 0x00
    String_1413B41E0 tName;       // 0x08
    void* p30;                    // 0x30
    Pair_1413B41E0 t38;           // 0x38
    int n48;                      // 0x48
    bool b4C;                     // 0x4C
    Pair_1413B41E0 t50;           // 0x50
    void* p60;                    // 0x60
    int n68;                      // 0x68

    Object_1413B41E0()
    {
        pVtbl = g_0000000141805778;
        p30 = 0;
        n48 = 0;
        b4C = false;
        n68 = 0;
        p60 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_1413B41E0
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Object_1413B41E0 tObject; };   // 0x10

    RefCountObj_1413B41E0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        tObject.Object_1413B41E0::Object_1413B41E0();
    }
};

struct SharedPtr_1413B41E0
{
    void* pObject;
    RefCountObj_1413B41E0* pRep;
};

struct Factory_1413B41E0
{
    SharedPtr_1413B41E0 Create();
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x00000001413B41E0
SharedPtr_1413B41E0 Factory_1413B41E0::Create()
{
    void* pMemory = GetAllocator()->Alloc(0x80, 0x10);
    RefCountObj_1413B41E0* pRep = new (pMemory) RefCountObj_1413B41E0;
    SharedPtr_1413B41E0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
