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

extern const char g_00000001417F39E8[];   // 0x00000001417F39E8
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_141236080
{
    void* pFields;
    UnknownFieldSet_141236080() : pFields(nullptr) {}
};

// A repeated field: its constructor zeroes it.
struct Repeated_141236080_20
{
    void* pElements;
    int n08;
    int n0C;
    Repeated_141236080_20()
        : pElements(0), n08(0), n0C(0)
    {
    }
};

// A repeated field: its constructor zeroes it.
struct Repeated_141236080_40
{
    void* pElements;
    int n08;
    int n0C;
    Repeated_141236080_40()
        : pElements(0), n08(0), n0C(0)
    {
    }
};

// A repeated field: its constructor zeroes it.
struct Repeated_141236080_58
{
    void* pElements;
    int n08;
    int n0C;
    Repeated_141236080_58()
        : pElements(0), n08(0), n0C(0)
    {
    }
};

// A repeated field: its constructor zeroes it.
struct Repeated_141236080_70
{
    void* pElements;
    int n08;
    int n0C;
    Repeated_141236080_70()
        : pElements(0), n08(0), n0C(0)
    {
    }
};

// A generated protobuf (2.x) message, 0x88 bytes.
struct Message_141236080
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_141236080 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    ProtoString_1413B9650* p18;
    Repeated_141236080_20 tRepeated20;   // 0x20
    unsigned char pad30[0x4];
    unsigned short n34;
    unsigned char pad36[0x2];
    unsigned int n38;
    unsigned char pad3C[0x4];
    Repeated_141236080_40 tRepeated40;   // 0x40
    unsigned char pad50[0x8];
    Repeated_141236080_58 tRepeated58;   // 0x58
    unsigned char pad68[0x8];
    Repeated_141236080_70 tRepeated70;   // 0x70
    unsigned char pad80[0x8];

    Message_141236080()
        : pVtbl(g_00000001417F39E8)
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
        n34 = 0;
        n38 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_141236080
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x4];
    Message_141236080* pSub;   // 0x18
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000141236080
Message_141236080* sub_0000000141236080(Owner_141236080* pThis)
{
    pThis->nHasBits |= 0x2;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_141236080;
    return pThis->pSub;
}
