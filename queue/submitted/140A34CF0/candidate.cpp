struct Device_0000000140A34CF0
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24();
    virtual void Bind(void* pResource);
};

struct Desc_0000000140A34CF0
{
    void* p0;                          // 0x00
    void* pResource;                   // 0x08
    void* pView;                       // 0x10
    int nSlot;                         // 0x18
};

struct State_0000000140A34CF0
{
    char aPad00[0x30];
    Device_0000000140A34CF0* pDevice;  // 0x30
    char aPad38[0x170 - 0x38];
    unsigned long long nPending;       // 0x170
    unsigned long long nDirty;         // 0x178
    char aPad180[0x1D8 - 0x180];
    void* pView;                       // 0x1D8
    int nSlot;                         // 0x1E0
    void Set(Desc_0000000140A34CF0* pDesc);
};

// 0x0000000140A34CF0
void State_0000000140A34CF0::Set(Desc_0000000140A34CF0* pDesc)
{
    pDevice->Bind(pDesc->pResource);
    void* pNewView = pDesc->pView;
    int nNewSlot = pDesc->nSlot;
    pView = pNewView;
    nDirty |= nPending;
    nSlot = nNewSlot;
}
