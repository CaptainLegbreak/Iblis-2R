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

extern const char g_00000001417320F0[];   // 0x00000001417320F0
extern const char g_0000000141820868[];   // 0x0000000141820868

// A string with an inline buffer; the top bit of the capacity marks the inline storage.
struct String_1414EE4F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char szBuffer[16];                      // 0x18

    String_1414EE4F0()
    {
        nSize = 0;
        pData = szBuffer;
        nCapacity = 0x800000000000000fULL;
        *pData = 0;
    }
};

struct Object_1413C8B50;
void sub_00000001415167D0(Object_1413C8B50* pObject);   // 0x00000001415167D0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_1413C8B50
{
    Object_1413C8B50() : pVtbl(g_0000000141820868)
    {
        sub_00000001415167D0(this);
    }

    const void* pVtbl;                      // 0x00
    String_1414EE4F0 tName;                 // 0x08
    char pad30[0x78];
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_1414EE4F0
{
    const void* pVtbl;            // 0x00
    long nUses;          // 0x08
    long nWeaks;         // 0x0C
    union { Object_1413C8B50 tObject; };   // 0x10

    RefCountObj_1414EE4F0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        tObject.Object_1413C8B50::Object_1413C8B50();
    }
};

struct SharedPtr_1414EE4F0
{
    Object_1413C8B50* pObject;
    RefCountObj_1414EE4F0* pRep;
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x00000001414EE4F0
SharedPtr_1414EE4F0 sub_00000001414EE4F0()
{
    void* pMemory = GetAllocator()->Alloc(sizeof(RefCountObj_1414EE4F0), 0x10);
    RefCountObj_1414EE4F0* pRep = new (pMemory) RefCountObj_1414EE4F0;
    SharedPtr_1414EE4F0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
