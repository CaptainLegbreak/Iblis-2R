// Binds the item's buffer as the index buffer (from the offset, with the given size, 16- or 32-bit indices), then
// tracks the item's resource when it has one.
struct Resource_140A2F2A0
{
    void* pVtable;
    void* pData;
};

struct Item_0000000140A2F790
{
    char aUnk00[0x10];
    unsigned long long nAddress;            // 0x10
    char aUnk18[0x48];
    Resource_140A2F2A0* pRef;               // 0x60
};

struct IndexView_0000000140A2F790
{
    unsigned long long nAddress;
    unsigned int nSize;
    unsigned int nFormat;
};

class Device_0000000140A2F790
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
    virtual void SetIndexBuffer(const IndexView_0000000140A2F790* pView);   // +0x158
};

struct Context_0000000140A2F790
{
    char aUnk00[0x30];
    Device_0000000140A2F790* pDevice;       // 0x30
    char aUnk38[0x20];
    void* pTracker;                         // 0x58
};

void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pRef);   // 0x0000000140A1EA30

// 0x0000000140A2F790
void sub_0000000140A2F790(Context_0000000140A2F790* pThis, Item_0000000140A2F790* pItem, unsigned int nOffset, unsigned int nSize, bool b32Bit)
{
    IndexView_0000000140A2F790 tView;
    tView.nAddress = pItem->nAddress + nOffset;
    tView.nSize = nSize;
    tView.nFormat = !b32Bit ? 57 : 42;
    pThis->pDevice->SetIndexBuffer(&tView);
    Resource_140A2F2A0* pRef = pItem->pRef;
    if (pRef && pRef->pData)
        sub_0000000140A1EA30(pThis->pTracker, pRef);
}
