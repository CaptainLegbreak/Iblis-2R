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

extern const char g_00000001417CFDB8[];   // 0x00000001417CFDB8
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_1411B0F40
{
    void* pFields;
    UnknownFieldSet_1411B0F40() : pFields(nullptr) {}
};

// A repeated field: its constructor zeroes it.
struct Repeated_1411B0F40_20
{
    void* pElements;
    int n08;
    int n0C;
    Repeated_1411B0F40_20()
        : pElements(0), n08(0), n0C(0)
    {
    }
};

// A generated protobuf (2.x) message, 0x38 bytes.
struct Message_1411B0F40
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_1411B0F40 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    ProtoString_1413B9650* p18;
    Repeated_1411B0F40_20 tRepeated20;   // 0x20
    unsigned char pad30[0x8];

    Message_1411B0F40()
        : pVtbl(g_00000001417CFDB8)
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
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// New(): a fresh default message.
// 0x00000001411B0F40
Message_1411B0F40* sub_00000001411B0F40()
{
    return new Message_1411B0F40;
}
