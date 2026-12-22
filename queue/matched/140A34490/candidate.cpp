struct Slots_140A39760;
void sub_0000000140A39760(Slots_140A39760* pSlots);   // 0x0000000140A39760

struct DescriptorHeap_140A34490;
struct ResidencySet_140A34490
{
    void* p00;                                  // 0x00
    unsigned long long nBase;                   // 0x08

    void sub_0000000140A39620(unsigned long long nCount, DescriptorHeap_140A34490* const& pHeap);   // 0x0000000140A39620
};
struct Item_140A34490
{
    unsigned char n00;                          // 0x00
    unsigned char nHeap;                        // 0x01
    char pad02[0xC - 2];
    unsigned int nCount;                        // 0x0C
};
struct Group_140A34490
{
    Item_140A34490* pItems;                     // 0x00
    unsigned int nItems;                        // 0x08
    char pad0C[0x18 - 0xC];
};
struct RootSignature_140A34490
{
    int nId;                                    // 0x00
    void* pSignature;                           // 0x08
    Group_140A34490* pGroups;                   // 0x10
    unsigned int nGroups;                       // 0x18
};
struct ICommandList_140A34490
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void SetRootSignature(void* pSignature);   // 0xF0
};
struct Device_140A34490
{
    char pad00[0xAF8];
    DescriptorHeap_140A34490* pAF8;             // 0xAF8
    char padB00[8];
    DescriptorHeap_140A34490* pB08;             // 0xB08
    char padB10[8];
    DescriptorHeap_140A34490* pB18;             // 0xB18
    char padB20[0xB48 - 0xB20];
    DescriptorHeap_140A34490* pB48;             // 0xB48
};
// non-original: inferred, the first heap is held in a one-pointer struct
struct HeapRef_140A34490
{
    DescriptorHeap_140A34490* pHeap;            // 0x00
};
struct CmdList_140A34490
{
    char pad00[0x28];
    Device_140A34490* pDevice;                  // 0x28
    ICommandList_140A34490* pList;              // 0x30
    char pad38[0xF8 - 0x38];
    void* pD8;                                  // 0xF8
    void* pE0;                                  // 0x100
    char pad108[0x128 - 0x108];
    const Group_140A34490* pGroups;             // 0x128
    unsigned int nGroups;                       // 0x130
    ResidencySet_140A34490 tSlots;              // 0x138

    void SetRootSignature(const RootSignature_140A34490* pRoot);
};

// Sets the root signature and fills the slots of its groups with the null descriptor of each item's kind.
// 0x0000000140A34490
void CmdList_140A34490::SetRootSignature(const RootSignature_140A34490* pRoot)
{
    pList->SetRootSignature(pRoot->pSignature);
    DescriptorHeap_140A34490* const h3 = pDevice->pB48;
    DescriptorHeap_140A34490* const h2 = pDevice->pB18;
    DescriptorHeap_140A34490* const h1 = pDevice->pB08;
    HeapRef_140A34490 h0;
    h0.pHeap = pDevice->pAF8;
    const Group_140A34490* const p = pRoot->pGroups;
    const unsigned int n = pRoot->nGroups;
    pGroups = p;
    nGroups = n;
    DescriptorHeap_140A34490* aHeaps[4] = { h0.pHeap, h1, h2, h3 };
    sub_0000000140A39760((Slots_140A39760*)&tSlots);
    for (unsigned int i = 0; i < nGroups; ++i)
    {
        const Group_140A34490& tGroup = pGroups[i];
        for (unsigned int j = 0; j < tGroup.nItems; ++j)
        {
            const Item_140A34490& tItem = tGroup.pItems[j];
            if (tItem.nCount != 0xFFFFFFFF)
                tSlots.sub_0000000140A39620(tSlots.nBase + tItem.nCount, aHeaps[tItem.nHeap]);
        }
    }
    pD8 = nullptr;
    pE0 = nullptr;
}
