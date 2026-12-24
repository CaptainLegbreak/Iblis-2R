// iblis: std:c++17
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};

extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// A repeated field: elements, current size, allocated size, total size.
struct RepeatedField_141377A20
{
    void** ppElements;
    int nCurrentSize;
    int nAllocatedSize;
    int nTotalSize;

    RepeatedField_141377A20() : ppElements(nullptr), nCurrentSize(0), nAllocatedSize(0), nTotalSize(0) {}
};

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_1412D59C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1412D59C0()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000full)
    {
        *pData = 0;
    }
};

extern const char g_0000000141711EF8[];   // 0x0000000141711EF8

// The generated message, 0x58 bytes.
struct Message_1413766B0
{
    const void* pVtbl;                         // 0x00
    LiteString_1412D59C0 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    RepeatedField_141377A20 tFirst;            // 0x38
    int n50;                                   // 0x50
    Message_1413766B0()
    {
        SharedCtor();
        pVtbl = g_0000000141711EF8;   // non-original placement: this unit models the vtable pointer as a field; the game stores it last here
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        n50 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};
static_assert(sizeof(Message_1413766B0) == 0x58, "message size");

extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// The make_shared control block: counts, then the message in place.
struct RefCountObj_1413766B0
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Message_1413766B0 tObject; };   // 0x10

    RefCountObj_1413766B0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        // non-original: value-initialization spelled out (zero the storage, then run the implicit constructor), since our
        // compiler null-checks a placement new here
        memset(&tObject, 0, sizeof(tObject));
        tObject.Message_1413766B0::Message_1413766B0();
    }
};
struct SharedPtr_1413766B0
{
    Message_1413766B0* pObject;
    RefCountObj_1413766B0* pRep;
};

// make_shared: allocates the control block with the message inside it and returns the shared pointer.
// 0x00000001413766B0
SharedPtr_1413766B0 sub_00000001413766B0()
{
    void* pMemory = GetAllocator()->Allocate(0x68, 0x10);
    RefCountObj_1413766B0* pRep = pMemory ? new (pMemory) RefCountObj_1413766B0 : nullptr;
    SharedPtr_1413766B0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
