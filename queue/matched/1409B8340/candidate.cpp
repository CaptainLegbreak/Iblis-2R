// 0x00000001409B8340  copies each entry's range into the context's buffer through the device, then records the
// entry's handle in the context's table

struct Resource_1409B8340
{
    char aUnknown0[0x10];
    unsigned long long nBase;    // 0x10
    char aUnknown18[0x48];
    void* pHandle;               // 0x60
};

struct Entry_1409B8340
{
    Resource_1409B8340* pResource;   // 0x00
    unsigned int nOffset;            // 0x08
    unsigned int nSize;              // 0x0C
    unsigned int nUnknown10;
    unsigned int nUnknown14;
};

struct Range_1409B8340
{
    unsigned long long nAddress;
    unsigned int nSize;
    unsigned int nFlags;
};

struct Device_1409B8340
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16();
    virtual void Copy(const Range_1409B8340* pRange, unsigned long long nDst);   // 0x88
};

struct Layout_1409B8340
{
    char aUnknown[0xF8];
    unsigned int nStride;   // 0xF8
};

struct Context_1409B8340
{
    char aUnknown0[8];
    Layout_1409B8340* pLayout;   // 0x08
    unsigned long long nBase;    // 0x10
    char aUnknown18[0x20];
    unsigned int* pOffsets;      // 0x38
    char aUnknown40[8];
    void** pHandles;             // 0x48
};

struct Owner_1409B8340
{
    char aUnknown0[0x68];
    Device_1409B8340* pDevice;   // 0x68

    void sub_00000001409B8340(Context_1409B8340* pContext, unsigned int nIndex, unsigned int nFirst,
        unsigned int nCount, const Entry_1409B8340* pEntries);
};

// 0x00000001409B8340
void Owner_1409B8340::sub_00000001409B8340(Context_1409B8340* pContext, unsigned int nIndex, unsigned int nFirst,
    unsigned int nCount, const Entry_1409B8340* pEntries)
{
    unsigned int nSlot = pContext->pOffsets[nIndex] + nFirst;
    unsigned int nStride = pContext->pLayout->nStride;
    struct { unsigned long long v; } nDstHeld;   // non-original: a one-member struct decides the register
    nDstHeld.v = pContext->nBase + nStride * nSlot;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const Entry_1409B8340& tEntry = pEntries[i];
        Resource_1409B8340* pResource = tEntry.pResource;
        Range_1409B8340 tRange;
        tRange.nSize = tEntry.nSize;
        tRange.nFlags = 0;
        tRange.nAddress = pResource->nBase + tEntry.nOffset;
        pDevice->Copy(&tRange, nDstHeld.v);
        pContext->pHandles[i + nSlot] = pResource->pHandle;
        nDstHeld.v += nStride;
    }
}
