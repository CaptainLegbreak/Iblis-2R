struct Resource_140A2F2A0
{
    void* pVtable;
    void* pData;
};

struct sub_0000000140A32540_Item
{
    char aUnk00[0x10];
    unsigned long long nAddress;            // 0x10
    char aUnk18[0x48];
    Resource_140A2F2A0* pRef;                          // 0x60
};

class sub_0000000140A32540_Device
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
    virtual void Bind(void* pSlot, unsigned long long nAddress);   // +0x130
};

struct sub_0000000140A32540_Context
{
    char aUnk00[0x10];
    sub_0000000140A32540_Device* pDevice;                    // 0x10
    char aUnk18[0x20];
    void* pTracker;                         // 0x38
};

void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pRef);   // 0x0000000140A1EA30

// 0x0000000140A32540
void sub_0000000140A32540(sub_0000000140A32540_Context* pThis, void* pSlot, sub_0000000140A32540_Item* pItem, unsigned int nOffset)
{
    if (!pItem)
        return;
    pThis->pDevice->Bind(pSlot, pItem->nAddress + nOffset);
    Resource_140A2F2A0* pRef = pItem->pRef;
    if (pRef && pRef->pData)
        sub_0000000140A1EA30(pThis->pTracker, pRef);
}
