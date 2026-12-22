// 0x0000000140A2AF50  copies each entry's range into the context's buffer through the device, then records the
// entry's handle in the context's table

struct Resource_140A2AF50
{
    char aUnknown0[0x10];
    unsigned long long nBase;    // 0x10
    char aUnknown18[0x48];
    void* pHandle;               // 0x60
};

struct Entry_140A2AF50
{
    Resource_140A2AF50* pResource;   // 0x00
    unsigned int nOffset;            // 0x08
    unsigned int nSize;              // 0x0C
    unsigned int nUnknown10;
    unsigned int nUnknown14;
};

struct Range_140A2AF50
{
    unsigned long long nAddress;
    unsigned int nSize;
    unsigned int nFlags;
};

struct Device_140A2AF50
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16();
    virtual void Copy(const Range_140A2AF50* pRange, unsigned long long nDst);   // 0x88
};

struct Layout_140A2AF50
{
    char aUnknown[0xF8];
    unsigned int nStride;   // 0xF8
};

struct Context_140A2AF50
{
    char aUnknown0[8];
    Layout_140A2AF50* pLayout;   // 0x08
    unsigned long long nBase;    // 0x10
    char aUnknown18[0x20];
    unsigned int* pOffsets;      // 0x38
    char aUnknown40[8];
    void** pHandles;             // 0x48
};

struct Owner_140A2AF50
{
    char aUnknown0[0x68];
    Device_140A2AF50* pDevice;   // 0x68

    void sub_0000000140A2AF50(Context_140A2AF50* pContext, unsigned int nIndex, unsigned int nFirst,
        unsigned int nCount, const Entry_140A2AF50* pEntries);
};

// 0x0000000140A2AF50
void Owner_140A2AF50::sub_0000000140A2AF50(Context_140A2AF50* pContext, unsigned int nIndex, unsigned int nFirst,
    unsigned int nCount, const Entry_140A2AF50* pEntries)
{
    unsigned int nSlot = pContext->pOffsets[nIndex] + nFirst;
    unsigned int nStride = pContext->pLayout->nStride;
    struct { unsigned long long v; } nDstHeld;   // non-original: a one-member struct decides the register
    nDstHeld.v = pContext->nBase + nStride * nSlot;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const Entry_140A2AF50& tEntry = pEntries[i];
        Resource_140A2AF50* pResource = tEntry.pResource;
        Range_140A2AF50 tRange;
        tRange.nSize = tEntry.nSize;
        tRange.nFlags = 0;
        tRange.nAddress = pResource->nBase + tEntry.nOffset;
        pDevice->Copy(&tRange, nDstHeld.v);
        pContext->pHandles[i + nSlot] = pResource->pHandle;
        nDstHeld.v += nStride;
    }
}
