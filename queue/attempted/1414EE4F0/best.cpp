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
extern const char g_0000000141820868[];   // 0x0000000141820868
struct sub_00000001415167D0_Msg;
void sub_00000001415167D0(sub_00000001415167D0_Msg* m);   // 0x00000001415167D0

// A string with a 16-character buffer of its own; the capacity's top bit marks that buffer.
struct String_1414EE4F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    String_1414EE4F0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
    }
};

struct Object_1414EE4F0
{
    const void* pVtbl;                      // 0x00
    String_1414EE4F0 tName;                 // 0x08
    unsigned char aRest[0xA8 - 0x30];       // 0x30

    Object_1414EE4F0()
    {
        pVtbl = g_0000000141820868;
        sub_00000001415167D0((sub_00000001415167D0_Msg*)this);
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_1414EE4F0
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Object_1414EE4F0 tObject; };   // 0x10

    RefCountObj_1414EE4F0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        new (&tObject) Object_1414EE4F0;
    }
};

struct SharedPtr_1414EE4F0
{
    void* pObject;
    RefCountObj_1414EE4F0* pRep;
};

struct Factory_1414EE4F0
{
    SharedPtr_1414EE4F0 Create();
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x00000001414EE4F0
SharedPtr_1414EE4F0 Factory_1414EE4F0::Create()
{
    void* pMemory = GetAllocator()->Alloc(0xB8, 0x10);
    RefCountObj_1414EE4F0* pRep = new (pMemory) RefCountObj_1414EE4F0;
    SharedPtr_1414EE4F0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
