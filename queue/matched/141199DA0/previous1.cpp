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

extern const char g_00000001417E29A8[];   // 0x00000001417E29A8
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_141199DA0
{
    void* pFields;
    UnknownFieldSet_141199DA0() : pFields(nullptr) {}
};

// A repeated field: its constructor zeroes it.
struct Repeated_141199DA0_18
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_141199DA0_18()
        : pElements(0), n08(0), n0C(0), n10(0)
    {
    }
};

// A repeated field: its constructor zeroes it.
struct Repeated_141199DA0_30
{
    void* pElements;
    int n08;
    int n0C;
    Repeated_141199DA0_30()
        : pElements(0), n08(0), n0C(0)
    {
    }
};

// A generated protobuf (2.x) message, 0x50 bytes.
struct Message_141199DA0
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_141199DA0 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    Repeated_141199DA0_18 tRepeated18;   // 0x18
    Repeated_141199DA0_30 tRepeated30;   // 0x30
    unsigned char pad40[0x8];
    ProtoString_1413B9650* p48;

    Message_141199DA0()
        : pVtbl(g_00000001417E29A8)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p48 = pEmpty;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_141199DA0
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x64];
    Message_141199DA0* pSub;   // 0x78
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000141199DA0
Message_141199DA0* sub_0000000141199DA0(Owner_141199DA0* pThis)
{
    pThis->nHasBits |= 0x80;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_141199DA0;
    return pThis->pSub;
}
