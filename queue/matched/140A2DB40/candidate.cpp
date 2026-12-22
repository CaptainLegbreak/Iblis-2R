struct Resource_140A2F2A0
{
    void* pVtable;
    void* pData;
};

void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pRef);   // 0x0000000140A1EA30

class Device_140A2DB40
{
public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void CopyBufferRegion(void* pDest, unsigned long long nDestOffset, void* pSource, unsigned long long nSourceOffset, unsigned long long nSize);   // 0x78
};

struct Buffer_140A2DB40
{
    void* pVtable;                          // 0x00
    void* pHandle;                          // 0x08
    char unk0x10[0x60 - 0x10];
    Resource_140A2F2A0* pRef;               // 0x60
};

struct Region_140A2DB40
{
    unsigned int nSourceOffset;             // 0x00
    unsigned int nDestOffset;               // 0x04
    unsigned int nSize;                     // 0x08
};

struct Context_140A2DB40
{
    char unk0x00[0x10];
    Device_140A2DB40* pDevice;              // 0x10
    char unk0x18[0x38 - 0x18];
    void* pTracker;                         // 0x38
};

// Copies a region of pSource into pDest on the command list, then marks both buffers' resources as used in the tracker.
// 0x0000000140A2DB40
void sub_0000000140A2DB40(Context_140A2DB40* pThis, Buffer_140A2DB40* pSource, Buffer_140A2DB40* pDest, const Region_140A2DB40* pRegion)
{
    pThis->pDevice->CopyBufferRegion(pDest->pHandle, pRegion->nDestOffset, pSource->pHandle, pRegion->nSourceOffset, pRegion->nSize);
    Resource_140A2F2A0* pRef = pSource->pRef;
    if (pRef && pRef->pData)
        sub_0000000140A1EA30(pThis->pTracker, pRef);
    pRef = pDest->pRef;
    if (pRef && pRef->pData)
        sub_0000000140A1EA30(pThis->pTracker, pRef);
}
