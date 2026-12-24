extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct IUnknown_1409C8530
{
    virtual long QueryInterface(void* riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct IFreer_1409C8530
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* pMemory, void* pContext);
};

extern char g_000000014167D168[];   // 0x000000014167D168
extern char g_000000014167D148[];   // 0x000000014167D148

struct Desc_1409EBF00
{
    char pad00[0x18];
    unsigned short nVendorId;           // 0x18
    char pad1A[0x3A];
    unsigned char nFlags;               // 0x54
    char pad55[0x8B];
    IUnknown_1409C8530* p00;            // 0xE0
    IUnknown_1409C8530* p08;            // 0xE8
    IUnknown_1409C8530* p10;            // 0xF0
    IUnknown_1409C8530* p18;            // 0xF8
};

struct DefaultFreer_1409EBF00
{
    const char* pVtbl;                  // 0x00
    DefaultFreer_1409EBF00() { pVtbl = g_000000014167D168; }
};

struct VendorFreer_1409EBF00
{
    const char* pVtbl;                  // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    VendorFreer_1409EBF00() { pVtbl = g_000000014167D148; p08 = 0; p10 = 0; }
};

struct Resources_1409EBF00
{
    IUnknown_1409C8530* p00;            // 0x00
    IUnknown_1409C8530* p08;            // 0x08
    IUnknown_1409C8530* p10;            // 0x10
    IUnknown_1409C8530* p18;            // 0x18
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    void* p38;                          // 0x38
    void* p40;                          // 0x40
    void* p48;                          // 0x48
    void* p50;                          // 0x50
    void* p58;                          // 0x58
    void* p60;                          // 0x60
    void* p68;                          // 0x68
    IFreer_1409C8530* pFreer;           // 0x70
    DefaultFreer_1409EBF00 tDefault;    // 0x78
    VendorFreer_1409EBF00 tVendor;      // 0x80

    Resources_1409EBF00(Desc_1409EBF00* pDesc);
};

inline void AddRefInto_1409EBF00(IUnknown_1409C8530*& pSlot, IUnknown_1409C8530* pObject)
{
    if (pObject)
    {
        pSlot = pObject;
        pObject->AddRef();
    }
}

// Sets up the resource set from the device description: picks the vendor freer for vendor 0x8086 (unless the
// description's flag bit 0 is set) or the default freer, and takes references on the four interfaces.
// 0x00000001409EBF00
Resources_1409EBF00::Resources_1409EBF00(Desc_1409EBF00* pDesc)
    : p00(0), p08(0), p10(0), p18(0), p20(0), p28(0), p30(0), p38(0), p40(0), p48(0), p50(0), p58(0), p60(0), p68(0), pFreer(0)
{
    if (pDesc->nVendorId == 0x8086)
        pFreer = (IFreer_1409C8530*)&tVendor;
    if (!pFreer || (pDesc->nFlags & 1))
        pFreer = (IFreer_1409C8530*)&tDefault;
    AddRefInto_1409EBF00(p00, pDesc->p00);
    AddRefInto_1409EBF00(p08, pDesc->p08);
    AddRefInto_1409EBF00(p10, pDesc->p10);
    AddRefInto_1409EBF00(p18, pDesc->p18);
}
