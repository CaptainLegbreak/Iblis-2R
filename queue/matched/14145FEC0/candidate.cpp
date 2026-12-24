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
extern const char g_00000001417339E8[];   // 0x00000001417339E8

// A string with an inline buffer; the top bit of the capacity marks the inline storage.
struct String_14145FEC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char szBuffer[16];                      // 0x18

    String_14145FEC0()
    {
        nSize = 0;
        pData = szBuffer;
        nCapacity = 0x800000000000000fULL;
        *pData = 0;
    }
};

struct Object_14133A700;
void sub_0000000141488190(Object_14133A700* pObject);   // 0x0000000141488190
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_14133A700
{
    Object_14133A700() : pVtbl(g_00000001417339E8)
    {
        sub_0000000141488190(this);
    }

    const void* pVtbl;                      // 0x00
    String_14145FEC0 tName;                 // 0x08
    char pad30[0x78];
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_14145FEC0
{
    const void* pVtbl;            // 0x00
    long nUses;          // 0x08
    long nWeaks;         // 0x0C
    union { Object_14133A700 tObject; };   // 0x10

    RefCountObj_14145FEC0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        tObject.Object_14133A700::Object_14133A700();
    }
};

struct SharedPtr_14145FEC0
{
    Object_14133A700* pObject;
    RefCountObj_14145FEC0* pRep;
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x000000014145FEC0
SharedPtr_14145FEC0 sub_000000014145FEC0()
{
    void* pMemory = GetAllocator()->Alloc(sizeof(RefCountObj_14145FEC0), 0x10);
    RefCountObj_14145FEC0* pRep = new (pMemory) RefCountObj_14145FEC0;
    SharedPtr_14145FEC0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
