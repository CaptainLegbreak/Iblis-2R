// pm_dx12 command list: clear a depth-stencil view, then note the resource as used.
struct CpuHandle_1409BB600 { unsigned long long ptr; };
struct Rect_1409BB600 { int left; int top; int right; int bottom; };

struct GraphicsCommandList_1409BB600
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
    virtual void ClearDepthStencilView(CpuHandle_1409BB600 tView, int nFlags, float fDepth, unsigned char nStencil, unsigned int nRects, const Rect_1409BB600* pRects);   // 0x178
};

struct Resource_1409BC690
{
    void* pVtable;
    void* pData;
};
struct Tracker_1409BB600;

struct View_1409BB600
{
    void* p00;
    CpuHandle_1409BB600 tHandle;        // 0x08
    unsigned char pad10[0x30 - 0x10];
    Resource_1409BC690* pResource;      // 0x30
};

struct CmdList_1409BB600
{
    unsigned char pad00[0x30];
    GraphicsCommandList_1409BB600* pCommandList;   // 0x30
    unsigned char pad38[0x40 - 0x38];
    void* pPending;                                // 0x40
    unsigned char pad48[0x58 - 0x48];
    Tracker_1409BB600* pTracker;                   // 0x58
};

void sub_00000001409C4B20(char* pThis);   // 0x00000001409C4B20
void sub_00000001409ABE20(void* pTracker, Resource_1409BC690* pResource);   // 0x00000001409ABE20

// 0x00000001409BB600
void sub_00000001409BB600(CmdList_1409BB600* pThis, View_1409BB600* pView, unsigned char nFlags, float fDepth, unsigned char nStencil)
{
    if (pThis->pPending)
        sub_00000001409C4B20((char*)pThis);
    pThis->pCommandList->ClearDepthStencilView(pView->tHandle, nFlags, fDepth, nStencil, 0, 0);
    Resource_1409BC690* pResource = pView->pResource;
    if (pResource && pResource->pData)
        sub_00000001409ABE20(pThis->pTracker, pResource);
}
