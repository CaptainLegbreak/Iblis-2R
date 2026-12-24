struct Resource_1409BC690
{
    void* pVtable;
    void* pData;
};

void sub_00000001409C4B20(char* pThis);   // 0x00000001409C4B20
void sub_00000001409ABE20(void* pTracker, Resource_1409BC690* pRef);   // 0x00000001409ABE20

class Device_1409BB690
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
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual void vfunc47();
    virtual void Upload(void* pHandle, void* pSource, void* p3, void* p4);   // +0x180
};

struct Buffer_1409BB690
{
    char pad00[8];
    void* pHandle;                 // 0x08
    char pad10[0x20];
    Resource_1409BC690* pRef;      // 0x30
};

struct Context_1409BB690
{
    char pad00[0x30];
    Device_1409BB690* pDevice;     // 0x30
    char pad38[8];
    void* pPending;                // 0x40
    char pad48[0x10];
    void* pTracker;                // 0x58
};

// Uploads data into a buffer (flushing pending work first) and records the buffer's resource with the tracker.
// 0x00000001409BB690
void sub_00000001409BB690(Context_1409BB690* pThis, Buffer_1409BB690* pBuffer, void* pSource)
{
    if (pThis->pPending)
        sub_00000001409C4B20((char*)pThis);
    pThis->pDevice->Upload(pBuffer->pHandle, pSource, 0, 0);
    Resource_1409BC690* pRef = pBuffer->pRef;
    if (pRef && pRef->pData)
        sub_00000001409ABE20(pThis->pTracker, pRef);
}
