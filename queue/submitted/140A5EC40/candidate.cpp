extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct IUnknown_140A3B220
{
    virtual long QueryInterface(void* riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct IFreer_140A3B220
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* pMemory, void* pContext);
};

extern char g_000000014176A398[];   // 0x000000014176A398
extern char g_000000014176A378[];   // 0x000000014176A378

struct Desc_140A5EC40
{
    char pad00[0x18];
    unsigned short nVendorId;           // 0x18
    char pad1A[0x3A];
    unsigned char nFlags;               // 0x54
    char pad55[0x8B];
    IUnknown_140A3B220* p00;            // 0xE0
    IUnknown_140A3B220* p08;            // 0xE8
    IUnknown_140A3B220* p10;            // 0xF0
    IUnknown_140A3B220* p18;            // 0xF8
};

struct DefaultFreer_140A5EC40
{
    const char* pVtbl;                  // 0x00
    DefaultFreer_140A5EC40() { pVtbl = g_000000014176A398; }
};

struct VendorFreer_140A5EC40
{
    const char* pVtbl;                  // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    VendorFreer_140A5EC40() { pVtbl = g_000000014176A378; p08 = 0; p10 = 0; }
};

struct Resources_140A5EC40
{
    IUnknown_140A3B220* p00;            // 0x00
    IUnknown_140A3B220* p08;            // 0x08
    IUnknown_140A3B220* p10;            // 0x10
    IUnknown_140A3B220* p18;            // 0x18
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
    IFreer_140A3B220* pFreer;           // 0x70
    DefaultFreer_140A5EC40 tDefault;    // 0x78
    VendorFreer_140A5EC40 tVendor;      // 0x80

    Resources_140A5EC40(Desc_140A5EC40* pDesc);
};

inline void AddRefInto_140A5EC40(IUnknown_140A3B220*& pSlot, IUnknown_140A3B220* pObject)
{
    if (pObject)
    {
        pSlot = pObject;
        pObject->AddRef();
    }
}

// Sets up the resource set from the device description: picks the vendor freer for vendor 0x8086 (unless the
// description's flag bit 0 is set) or the default freer, and takes references on the four interfaces.
// 0x0000000140A5EC40
Resources_140A5EC40::Resources_140A5EC40(Desc_140A5EC40* pDesc)
    : p00(0), p08(0), p10(0), p18(0), p20(0), p28(0), p30(0), p38(0), p40(0), p48(0), p50(0), p58(0), p60(0), p68(0), pFreer(0)
{
    if (pDesc->nVendorId == 0x8086)
        pFreer = (IFreer_140A3B220*)&tVendor;
    if (!pFreer || (pDesc->nFlags & 1))
        pFreer = (IFreer_140A3B220*)&tDefault;
    AddRefInto_140A5EC40(p00, pDesc->p00);
    AddRefInto_140A5EC40(p08, pDesc->p08);
    AddRefInto_140A5EC40(p10, pDesc->p10);
    AddRefInto_140A5EC40(p18, pDesc->p18);
}
