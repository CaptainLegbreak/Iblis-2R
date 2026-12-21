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
extern const char g_0000000141806320[];   // 0x0000000141806320

// A string with an inline buffer; the top bit of the capacity marks the inline storage.
struct String_1413FDDB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char szBuffer[16];                      // 0x18

    String_1413FDDB0()
    {
        nSize = 0;
        pData = szBuffer;
        nCapacity = 0x800000000000000fULL;
        *pData = 0;
    }
};

struct Object_1413C8B50;
void sub_00000001413C87B0(Object_1413C8B50* pObject);   // 0x00000001413C87B0

struct Object_1413C8B50
{
    Object_1413C8B50() : pVtbl(g_0000000141806320)
    {
        p68 = 0;
        p70 = 0;
        n78 = 0;
        sub_00000001413C87B0(this);
    }

    const void* pVtbl;                      // 0x00
    String_1413FDDB0 tName;                 // 0x08
    char pad30[0x38];
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    int n78;                                // 0x78
    char pad7C[0x24];
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_1413FDDB0
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Object_1413C8B50 tObject; };   // 0x10

    RefCountObj_1413FDDB0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        tObject.Object_1413C8B50::Object_1413C8B50();
    }
};

struct SharedPtr_1413FDDB0
{
    Object_1413C8B50* pObject;
    RefCountObj_1413FDDB0* pRep;
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x00000001413FDDB0
SharedPtr_1413FDDB0 sub_00000001413FDDB0()
{
    void* pMemory = GetAllocator()->Alloc(sizeof(RefCountObj_1413FDDB0), 0x10);
    RefCountObj_1413FDDB0* pRep = new (pMemory) RefCountObj_1413FDDB0;
    SharedPtr_1413FDDB0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
