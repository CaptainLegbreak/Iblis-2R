struct Resource_1409BC690
{
    void* pVtable;
    void* pData;
};

struct sub_00000001409BC640_Item
{
    char aUnk00[0x10];
    unsigned long long nAddress;            // 0x10
    char aUnk18[0x48];
    Resource_1409BC690* pRef;                          // 0x60
};

class sub_00000001409BC640_Device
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

struct sub_00000001409BC640_Context
{
    char aUnk00[0x30];
    sub_00000001409BC640_Device* pDevice;                    // 0x30
    char aUnk38[0x20];
    void* pTracker;                         // 0x58
};

void sub_00000001409ABE20(void* pTracker, Resource_1409BC690* pRef);   // 0x00000001409ABE20

// 0x00000001409BC640
void sub_00000001409BC640(sub_00000001409BC640_Context* pThis, void* pSlot, sub_00000001409BC640_Item* pItem, unsigned int nOffset)
{
    if (!pItem)
        return;
    pThis->pDevice->Bind(pSlot, pItem->nAddress + nOffset);
    Resource_1409BC690* pRef = pItem->pRef;
    if (pRef && pRef->pData)
        sub_00000001409ABE20(pThis->pTracker, pRef);
}
