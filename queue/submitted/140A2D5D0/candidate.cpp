struct Resource_140A2F2A0
{
    void* pVtable;
    void* pData;
};

void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pRef);   // 0x0000000140A1EA30

class Device_140A2D5D0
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

struct Buffer_140A2D5D0
{
    void* pVtable;                          // 0x00
    void* pHandle;                          // 0x08
    char unk0x10[0x60 - 0x10];
    Resource_140A2F2A0* pRef;               // 0x60
};

struct Context_140A2D5D0
{
    char unk0x00[0x10];
    Device_140A2D5D0* pDevice;              // 0x10
    char unk0x18[0x38 - 0x18];
    void* pTracker;                         // 0x38
};

// Copies pSource into pDest on the device, then marks both buffers' resources as used in the tracker.
// 0x0000000140A2D5D0
void sub_0000000140A2D5D0(Context_140A2D5D0* pThis, Buffer_140A2D5D0* pSource, Buffer_140A2D5D0* pDest)
{
    pThis->pDevice->Copy(pDest->pHandle, pSource->pHandle);
    Resource_140A2F2A0* pRef = pSource->pRef;
    if (pRef && pRef->pData)
        sub_0000000140A1EA30(pThis->pTracker, pRef);
    pRef = pDest->pRef;
    if (pRef && pRef->pData)
        sub_0000000140A1EA30(pThis->pTracker, pRef);
}
