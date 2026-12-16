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

extern const char g_000000014174FBE8[];   // 0x000000014174FBE8
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_140729470
{
    void* pFields;
    UnknownFieldSet_140729470() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x40 bytes.
struct Message_140729470
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_140729470 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    ProtoString_1413B9650* p18;
    unsigned int n20;
    unsigned int n24;
    ProtoString_1413B9650* p28;
    ProtoString_1413B9650* p30;
    unsigned int n38;
    unsigned int n3C;

    Message_140729470()
        : pVtbl(g_000000014174FBE8)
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
        p28 = pEmpty;
        p30 = pEmpty;
        n20 = 0;
        n24 = 0;
        n38 = 0;
        n3C = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_140729470
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x44];
    Message_140729470* pSub;   // 0x58
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000140729470
Message_140729470* sub_0000000140729470(Owner_140729470* pThis)
{
    pThis->nHasBits |= 0x40;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_140729470;
    return pThis->pSub;
}
