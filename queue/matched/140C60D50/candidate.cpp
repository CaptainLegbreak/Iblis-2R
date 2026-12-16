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

extern const char g_00000001417CE600[];   // 0x00000001417CE600
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_140C60D50
{
    void* pFields;
    UnknownFieldSet_140C60D50() : pFields(nullptr) {}
};

// A repeated field: its constructor zeroes it.
struct Repeated_140C60D50_28
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_140C60D50_28()
        : pElements(0), n08(0), n0C(0), n10(0)
    {
    }
};

// A repeated field: its constructor zeroes it.
struct Repeated_140C60D50_40
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_140C60D50_40()
        : pElements(0), n08(0), n0C(0), n10(0)
    {
    }
};

// A generated protobuf (2.x) message, 0x60 bytes.
struct Message_140C60D50
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_140C60D50 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    void* n18;
    ProtoString_1413B9650* p20;
    Repeated_140C60D50_28 tRepeated28;   // 0x28
    Repeated_140C60D50_40 tRepeated40;   // 0x40
    unsigned int n58;
    unsigned char pad5C[0x4];

    Message_140C60D50()
        : pVtbl(g_00000001417CE600)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = pEmpty;
        n18 = 0;
        n58 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_140C60D50
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0xC];
    Message_140C60D50* pSub;   // 0x20
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000140C60D50
Message_140C60D50* sub_0000000140C60D50(Owner_140C60D50* pThis)
{
    pThis->nHasBits |= 0x2;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_140C60D50;
    return pThis->pSub;
}
