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

extern const char g_0000000141750688[];   // 0x0000000141750688
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_140713A20
{
    void* pFields;
    UnknownFieldSet_140713A20() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x80 bytes of numeric fields.
struct Message_140713A20
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_140713A20 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    int n18;   // 0x18
    int n1C;   // 0x1C
    int n20;   // 0x20
    int n24;   // 0x24
    int n28;   // 0x28
    int n2C;   // 0x2C
    int n30;   // 0x30
    int n34;   // 0x34
    int n38;   // 0x38
    int n3C;   // 0x3C
    long long q40;   // 0x40
    long long q48;   // 0x48
    long long q50;   // 0x50
    long long q58;   // 0x58
    long long q60;   // 0x60
    long long q68;   // 0x68
    long long q70;   // 0x70
    int n78;   // 0x78
    Message_140713A20()
        : pVtbl(g_0000000141750688)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        n24 = 0;
        n28 = 0;
        n3C = 0;
        n2C = 0;
        n30 = 0;
        n34 = 0;
        n38 = 0;
        q40 = 0;
        q48 = 0;
        q50 = 0;
        q58 = 0;
        q60 = 0;
        q68 = 0;
        q70 = 0;
        n78 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_140713A20
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x54];
    Message_140713A20* pSub;   // 0x68
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000140713A20
Message_140713A20* sub_0000000140713A20(Owner_140713A20* pThis)
{
    pThis->nHasBits |= 0x400;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_140713A20();
    return pThis->pSub;
}
