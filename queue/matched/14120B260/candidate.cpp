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

extern const char g_00000001417CB6D8[];   // 0x00000001417CB6D8
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_14120B260
{
    void* pFields;
    UnknownFieldSet_14120B260() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x68 bytes.
struct Message_14120B260
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_14120B260 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    ProtoString_1413B9650* p18;
    ProtoString_1413B9650* p20;
    ProtoString_1413B9650* p28;
    ProtoString_1413B9650* p30;
    ProtoString_1413B9650* p38;
    ProtoString_1413B9650* p40;
    ProtoString_1413B9650* p48;
    void* n50;
    unsigned int n58;
    unsigned short n5C;
    unsigned char pad5E[0x2];
    void* n60;

    Message_14120B260()
        : pVtbl(g_00000001417CB6D8)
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
        p20 = pEmpty;
        p28 = pEmpty;
        p30 = pEmpty;
        p38 = pEmpty;
        p40 = pEmpty;
        p48 = pEmpty;
        n50 = 0;
        n58 = 0;
        n5C = 0;
        n60 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_14120B260
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x4];
    Message_14120B260* pSub;   // 0x18
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x000000014120B260
Message_14120B260* sub_000000014120B260(Owner_14120B260* pThis)
{
    pThis->nHasBits |= 0x1;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_14120B260;
    return pThis->pSub;
}
