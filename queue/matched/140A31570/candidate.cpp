struct Resource_140A2F2A0
{
    void* pVtable;
    void* pData;
};

void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pRef);   // 0x0000000140A1EA30

struct Item_140A31570
{
    char aUnk00[0x08];
    void* pResource;                 // 0x08
    char aUnk10[0x30 - 0x10];
    Resource_140A2F2A0* pRef;        // 0x30
};

class Device_140A31570
{
public:
    virtual void vfunc00(); virtual void vfunc01(); virtual void vfunc02(); virtual void vfunc03();
    virtual void vfunc04(); virtual void vfunc05(); virtual void vfunc06(); virtual void vfunc07();
    virtual void vfunc08(); virtual void vfunc09(); virtual void vfunc10(); virtual void vfunc11();
    virtual void vfunc12(); virtual void vfunc13(); virtual void vfunc14(); virtual void vfunc15();
    virtual void vfunc16(); virtual void vfunc17(); virtual void vfunc18(); virtual void vfunc19();
    virtual void vfunc20(); virtual void vfunc21(); virtual void vfunc22(); virtual void vfunc23();
    virtual void vfunc24(); virtual void vfunc25(); virtual void vfunc26(); virtual void vfunc27();
    virtual void vfunc28(); virtual void vfunc29(); virtual void vfunc30(); virtual void vfunc31();
    virtual void vfunc32(); virtual void vfunc33(); virtual void vfunc34(); virtual void vfunc35();
    virtual void vfunc36(); virtual void vfunc37(); virtual void vfunc38(); virtual void vfunc39();
    virtual void vfunc40(); virtual void vfunc41(); virtual void vfunc42(); virtual void vfunc43();
    virtual void vfunc44(); virtual void vfunc45(); virtual void vfunc46(); virtual void vfunc47();
    virtual void Set(void* pResource, void* pValue, void* pArg3, void* pArg4);   // +0x180
};

struct Context_140A31570
{
    char aUnk00[0x10];
    Device_140A31570* pDevice;       // 0x10
    char aUnk18[0x20 - 0x18];
    void* pPending;                  // 0x20
    char aUnk28[0x38 - 0x28];
    void* pTracker;                  // 0x38
};

void sub_0000000140A37810(char* pOuter);   // 0x0000000140A37810

// The context sits 0x20 bytes into its owner; pending work is flushed through the owner first.
// 0x0000000140A31570
void sub_0000000140A31570(Context_140A31570* pThis, Item_140A31570* pItem, void* pValue)
{
    if (pThis->pPending)
        sub_0000000140A37810((char*)pThis - 0x20);
    pThis->pDevice->Set(pItem->pResource, pValue, 0, 0);
    Resource_140A2F2A0* pRef = pItem->pRef;
    if (pRef && pRef->pData)
        sub_0000000140A1EA30(pThis->pTracker, pRef);
}
