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

extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// A repeated field: elements, current size, allocated size, total size.
struct RepeatedField_141406840
{
    void** ppElements;
    int nCurrentSize;
    int nAllocatedSize;
    int nTotalSize;

    RepeatedField_141406840() : ppElements(nullptr), nCurrentSize(0), nAllocatedSize(0), nTotalSize(0) {}
};

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_141360490
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_141360490()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000full)
    {
        *pData = 0;
    }
};

extern const char g_000000014180AFF0[];   // 0x000000014180AFF0

// The generated message of verified 0x141406840, 0x78 bytes.
struct Message_141406840
{
    const void* pVtbl;                         // 0x00
    LiteString_141360490 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    void* p38;                                 // 0x38
    RepeatedField_141406840 tFirst;            // 0x40
    RepeatedField_141406840 tSecond;           // 0x58
    bool b70;                                  // 0x70
    int n74;                                   // 0x74
    Message_141406840()
    {
        SharedCtor();
        pVtbl = g_000000014180AFF0;   // non-original placement: this unit models the vtable pointer as a field; the game stores it last here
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
static_assert(sizeof(Message_141406840) == 0x78, "message size");

extern const char g_00000001417320F0[];   // 0x00000001417320F0
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// The make_shared control block: counts, then the message in place.
struct RefCountObj_141405AA0
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Message_141406840 tObject; };   // 0x10

    RefCountObj_141405AA0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        // non-original: value-initialization spelled out (zero the storage, then run the implicit constructor), since our
        // compiler null-checks a placement new here
        memset(&tObject, 0, sizeof(tObject));
        tObject.Message_141406840::Message_141406840();
    }
};
struct SharedPtr_141405AA0
{
    Message_141406840* pObject;
    RefCountObj_141405AA0* pRep;
};

// make_shared: allocates the control block with the message inside it and returns the shared pointer.
// 0x0000000141405AA0
SharedPtr_141405AA0 sub_0000000141405AA0()
{
    void* pMemory = GetAllocator()->Allocate(0x88, 0x10);
    RefCountObj_141405AA0* pRep = pMemory ? new (pMemory) RefCountObj_141405AA0 : nullptr;
    SharedPtr_141405AA0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
