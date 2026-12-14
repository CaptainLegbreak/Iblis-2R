// pm_dx12 command list: clear a depth-stencil view, then note the resource as used.
struct CpuHandle_140A2E210 { unsigned long long ptr; };
struct Rect_140A2E210 { int left; int top; int right; int bottom; };

struct GraphicsCommandList_140A2E210
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46();
    virtual void ClearDepthStencilView(CpuHandle_140A2E210 tView, int nFlags, float fDepth, unsigned char nStencil, unsigned int nRects, const Rect_140A2E210* pRects);   // 0x178
};

struct Resource_140A2F2A0
{
    void* pVtable;
    void* pData;
};
struct Tracker_140A2E210;

struct View_140A2E210
{
    void* p00;
    CpuHandle_140A2E210 tHandle;        // 0x08
    unsigned char pad10[0x30 - 0x10];
    Resource_140A2F2A0* pResource;      // 0x30
};

struct CmdList_140A2E210
{
    unsigned char pad00[0x30];
    GraphicsCommandList_140A2E210* pCommandList;   // 0x30
    unsigned char pad38[0x40 - 0x38];
    void* pPending;                                // 0x40
    unsigned char pad48[0x58 - 0x48];
    Tracker_140A2E210* pTracker;                   // 0x58
};

void sub_0000000140A37810(char* pThis);   // 0x0000000140A37810
void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pResource);   // 0x0000000140A1EA30

// 0x0000000140A2E210
void sub_0000000140A2E210(CmdList_140A2E210* pThis, View_140A2E210* pView, unsigned char nFlags, float fDepth, unsigned char nStencil)
{
    if (pThis->pPending)
        sub_0000000140A37810((char*)pThis);
    pThis->pCommandList->ClearDepthStencilView(pView->tHandle, nFlags, fDepth, nStencil, 0, 0);
    Resource_140A2F2A0* pResource = pView->pResource;
    if (pResource && pResource->pData)
        sub_0000000140A1EA30(pThis->pTracker, pResource);
}
