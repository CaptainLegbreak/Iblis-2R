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

extern const char g_000000014174E620[];   // 0x000000014174E620
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_140747130
{
    void* pFields;
    UnknownFieldSet_140747130() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x38 bytes: three strings and two bools.
struct Message_140747130
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_140747130 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    ProtoString_1413B9650* p18;                // 0x18
    ProtoString_1413B9650* p20;                // 0x20
    ProtoString_1413B9650* p28;                // 0x28
    bool b30;                                  // 0x30
    bool b31;                                  // 0x31
    Message_140747130()
        : pVtbl(g_000000014174E620)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p18 = pEmpty;
        p20 = pEmpty;
        p28 = pEmpty;
        b30 = false;
        b31 = false;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_140747130
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x1C];
    Message_140747130* pSub;   // 0x30
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x140747130
Message_140747130* sub_0000000140747130(Owner_140747130* pThis)
{
    pThis->nHasBits |= 0x8;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_140747130();
    return pThis->pSub;
}
