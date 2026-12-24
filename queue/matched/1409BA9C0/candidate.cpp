struct Resource_1409BC690
{
    void* pVtable;
    void* pData;
};

void sub_00000001409ABE20(void* pTracker, Resource_1409BC690* pRef);   // 0x00000001409ABE20

class Device_1409BA9C0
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
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void Copy(void* pDest, void* pSource);   // 0x88
};

struct Buffer_1409BA9C0
{
    void* pVtable;                          // 0x00
    void* pHandle;                          // 0x08
    char unk0x10[0x60 - 0x10];
    Resource_1409BC690* pRef;               // 0x60
};

struct Context_1409BA9C0
{
    char unk0x00[0x10];
    Device_1409BA9C0* pDevice;              // 0x10
    char unk0x18[0x38 - 0x18];
    void* pTracker;                         // 0x38
};

// Copies pSource into pDest on the device, then marks both buffers' resources as used in the tracker.
// 0x00000001409BA9C0
void sub_00000001409BA9C0(Context_1409BA9C0* pThis, Buffer_1409BA9C0* pSource, Buffer_1409BA9C0* pDest)
{
    pThis->pDevice->Copy(pDest->pHandle, pSource->pHandle);
    Resource_1409BC690* pRef = pSource->pRef;
    if (pRef && pRef->pData)
        sub_00000001409ABE20(pThis->pTracker, pRef);
    pRef = pDest->pRef;
    if (pRef && pRef->pData)
        sub_00000001409ABE20(pThis->pTracker, pRef);
}
