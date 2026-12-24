extern const char g_0000000141675DA0[];   // 0x0000000141675DA0
extern const char g_0000000141675DD0[];   // 0x0000000141675DD0
extern const char g_000000014164FF38[];   // 0x000000014164FF38

struct IAllocator_1409A3170
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct Caps_1409A3170
{
    char pad000[0x1AA];
    bool bSupported;                        // 0x1AA
};

struct Device_1409A3170
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual Caps_1409A3170* GetCaps();      // 0x78
    char pad08[8];
    IAllocator_1409A3170* pAllocator;       // 0x10
};

// The layout part of a description.
struct Layout_1409A3170
{
    unsigned int nType;                     // 0x00
    unsigned int nStride;                   // 0x04
    unsigned long long nSize;               // 0x08
    unsigned long long nUsage;              // 0x10
};

// What the caller asks for.
struct Desc_1409A3170
{
    Layout_1409A3170 tLayout;               // 0x00
    bool bFlag;                             // 0x18
    bool bShared;                           // 0x19
    unsigned long long nTag;                // 0x20
};

// What the object keeps of it.
struct Info_1409A3170
{
    Layout_1409A3170 tLayout;               // 0x00
    unsigned long long nTag;                // 0x18
};

struct Resource_1409A4150;
void Heap_1409ADCC0(Resource_1409A4150* pThis, IAllocator_1409A3170* pAllocator);   // 0x00000001409A4150

// The buffer object (0xE8 bytes): two vtables, the resource part from +0x08.
struct Buffer_1409A3170
{
    const void* pVtbl;                      // 0x00
    const void* pResourceVtbl;              // 0x08
    char pad010[0x40 - 0x10];
    bool bFlag;                             // 0x40
    char pad041[0x80 - 0x41];
    unsigned int nStride;                   // 0x80
    unsigned int nCount;                    // 0x84
    unsigned int nPitch;                    // 0x88
    char pad08C[0xB8 - 0x8C];
    unsigned int nFlags;                    // 0xB8
    char padBC[0xC0 - 0xBC];
    Device_1409A3170* pDevice;              // 0xC0
    Info_1409A3170 tInfo;                   // 0xC8
};

// Creates a buffer for the description when the device supports it, else null.
// 0x00000001409A3170
Buffer_1409A3170* sub_00000001409A3170(Device_1409A3170* pDevice, const Desc_1409A3170* pDesc)
{
    if (!pDevice->GetCaps()->bSupported)
        return nullptr;
    Buffer_1409A3170* pBuffer = (Buffer_1409A3170*)pDevice->pAllocator->Alloc(0xE8, 8);
    pBuffer->pVtbl = g_000000014164FF38;
    Heap_1409ADCC0(reinterpret_cast<Resource_1409A4150*>(&pBuffer->pResourceVtbl), pDevice->pAllocator);
    pBuffer->pVtbl = g_0000000141675DA0;
    pBuffer->pDevice = pDevice;
    pBuffer->pResourceVtbl = g_0000000141675DD0;
    pBuffer->tInfo.tLayout = pDesc->tLayout;
    pBuffer->tInfo.nTag = pDesc->nTag;
    pBuffer->nStride = pBuffer->tInfo.tLayout.nStride;
    pBuffer->nCount = (unsigned int)(pBuffer->tInfo.tLayout.nSize / pBuffer->tInfo.tLayout.nStride);
    pBuffer->nPitch = pBuffer->tInfo.tLayout.nStride;
    pBuffer->bFlag = pDesc->bFlag;
    if (pDesc->bShared)
        pBuffer->nFlags |= 8;
    return pBuffer;
}
