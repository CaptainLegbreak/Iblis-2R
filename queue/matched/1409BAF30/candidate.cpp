struct Resource_1409BC690
{
    void* pVtable;
    void* pData;
};

void sub_00000001409ABE20(void* pTracker, Resource_1409BC690* pRef);   // 0x00000001409ABE20

class Device_1409BAF30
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

struct Buffer_1409BAF30
{
    void* pVtable;                          // 0x00
    void* pHandle;                          // 0x08
    char unk0x10[0x60 - 0x10];
    Resource_1409BC690* pRef;               // 0x60
};

struct Region_1409BAF30
{
    unsigned int nSourceOffset;             // 0x00
    unsigned int nDestOffset;               // 0x04
    unsigned int nSize;                     // 0x08
};

struct Context_1409BAF30
{
    char unk0x00[0x10];
    Device_1409BAF30* pDevice;              // 0x10
    char unk0x18[0x38 - 0x18];
    void* pTracker;                         // 0x38
};

// Copies a region of pSource into pDest on the command list, then marks both buffers' resources as used in the tracker.
// 0x00000001409BAF30
void sub_00000001409BAF30(Context_1409BAF30* pThis, Buffer_1409BAF30* pSource, Buffer_1409BAF30* pDest, const Region_1409BAF30* pRegion)
{
    pThis->pDevice->CopyBufferRegion(pDest->pHandle, pRegion->nDestOffset, pSource->pHandle, pRegion->nSourceOffset, pRegion->nSize);
    Resource_1409BC690* pRef = pSource->pRef;
    if (pRef && pRef->pData)
        sub_00000001409ABE20(pThis->pTracker, pRef);
    pRef = pDest->pRef;
    if (pRef && pRef->pData)
        sub_00000001409ABE20(pThis->pTracker, pRef);
}
