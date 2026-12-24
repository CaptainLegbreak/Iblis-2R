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

extern const char g_000000014171E280[];   // 0x000000014171E280

// The generated message of verified 0x141377A20, 0x78 bytes.
struct Message_141377A20
{
    const void* pVtbl;                         // 0x00
    LiteString_1412D59C0 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    void* p38;                                 // 0x38
    RepeatedField_141377A20 tFirst;            // 0x40
    RepeatedField_141377A20 tSecond;           // 0x58
    bool b70;                                  // 0x70
    int n74;                                   // 0x74
    Message_141377A20()
    {
        SharedCtor();
        pVtbl = g_000000014171E280;   // non-original placement: this unit models the vtable pointer as a field; the game stores it last here
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        p38 = nullptr;
        b70 = false;
        n74 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};
static_assert(sizeof(Message_141377A20) == 0x78, "message size");

extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// The make_shared control block: counts, then the message in place.
struct RefCountObj_141376C90
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Message_141377A20 tObject; };   // 0x10

    RefCountObj_141376C90()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        // non-original: value-initialization spelled out (zero the storage, then run the implicit constructor), since our
        // compiler null-checks a placement new here
        memset(&tObject, 0, sizeof(tObject));
        tObject.Message_141377A20::Message_141377A20();
    }
};
struct SharedPtr_141376C90
{
    Message_141377A20* pObject;
    RefCountObj_141376C90* pRep;
};

// make_shared: allocates the control block with the message inside it and returns the shared pointer.
// 0x0000000141376C90
SharedPtr_141376C90 sub_0000000141376C90()
{
    void* pMemory = GetAllocator()->Allocate(0x88, 0x10);
    RefCountObj_141376C90* pRep = pMemory ? new (pMemory) RefCountObj_141376C90 : nullptr;
    SharedPtr_141376C90 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
