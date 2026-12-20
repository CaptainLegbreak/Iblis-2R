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

extern const char g_00000001417F4FD0[];   // 0x00000001417F4FD0
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_141262670
{
    void* pFields;
    UnknownFieldSet_141262670() : pFields(nullptr) {}
};

// protobuf 2.x RepeatedPtrFieldBase: element array, current, allocated and total sizes.
struct RepeatedPtrField_141262670
{
    void** ppElements;                         // 0x00
    int nCurrentSize;                          // 0x08
    int nAllocatedSize;                        // 0x0C
    int nTotalSize;                            // 0x10

    RepeatedPtrField_141262670() : ppElements(nullptr), nCurrentSize(0), nAllocatedSize(0), nTotalSize(0) {}
};

// A generated protobuf (2.x) message, 0x40 bytes: a string field, a repeated message field and an int field that
// defaults to 1.
struct Message_141262670
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_141262670 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    ProtoString_1413B9650* p18;                // 0x18
    RepeatedPtrField_141262670 tRepeated;      // 0x20
    int n38;                                   // 0x38

    Message_141262670()
        : pVtbl(g_00000001417F4FD0)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = pEmpty;
        n38 = 1;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_141262670
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x14];
    Message_141262670* pSub;   // 0x28
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000141262670
Message_141262670* sub_0000000141262670(Owner_141262670* pThis)
{
    pThis->nHasBits |= 0x4;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_141262670;
    return pThis->pSub;
}
