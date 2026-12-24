struct Slots_1409C6A70;
void sub_00000001409C6A70(Slots_1409C6A70* pSlots);   // 0x00000001409C6A70

struct DescriptorHeap_1409C1EC0;
struct ResidencySet_1409C1EC0
{
    void* p00;                                  // 0x00
    unsigned long long nBase;                   // 0x08

    void Resize(unsigned long long nCount, DescriptorHeap_1409C1EC0* const& pHeap);   // 0x00000001409C6930
};
struct Item_1409C1EC0
{
    unsigned char n00;                          // 0x00
    unsigned char nHeap;                        // 0x01
    char pad02[0xC - 2];
    unsigned int nCount;                        // 0x0C
};
struct Group_1409C1EC0
{
    Item_1409C1EC0* pItems;                     // 0x00
    unsigned int nItems;                        // 0x08
    char pad0C[0x18 - 0xC];
};
struct RootSignature_1409C1EC0
{
    int nId;                                    // 0x00
    void* pSignature;                           // 0x08
    Group_1409C1EC0* pGroups;                   // 0x10
    unsigned int nGroups;                       // 0x18
};
struct ICommandList_1409C1EC0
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
    virtual void SetRootSignature(void* pSignature);   // 0xE8
};
struct Device_1409C1EC0
{
    char pad00[0xAF8];
    DescriptorHeap_1409C1EC0* pAF8;             // 0xAF8
    char padB00[8];
    DescriptorHeap_1409C1EC0* pB08;             // 0xB08
    char padB10[8];
    DescriptorHeap_1409C1EC0* pB18;             // 0xB18
    char padB20[0xB48 - 0xB20];
    DescriptorHeap_1409C1EC0* pB48;             // 0xB48
};
// non-original: inferred, the first heap is held in a one-pointer struct
struct HeapRef_1409C1EC0
{
    DescriptorHeap_1409C1EC0* pHeap;            // 0x00
};
struct CmdList_1409C1EC0
{
    char pad00[0x28];
    Device_1409C1EC0* pDevice;                  // 0x28
    ICommandList_1409C1EC0* pList;              // 0x30
    char pad38[0x170 - 0x38];
    void* pD8;                                  // 0x170
    void* pE0;                                  // 0x178
    char pad180[0x1A0 - 0x180];
    const Group_1409C1EC0* pGroups;             // 0x1A0
    unsigned int nGroups;                       // 0x1A8
    ResidencySet_1409C1EC0 tSlots;              // 0x1B0

    void SetRootSignature(const RootSignature_1409C1EC0* pRoot);
};

// Sets the root signature and fills the slots of its groups with the null descriptor of each item's kind.
// 0x00000001409C1EC0
void CmdList_1409C1EC0::SetRootSignature(const RootSignature_1409C1EC0* pRoot)
{
    pList->SetRootSignature(pRoot->pSignature);
    DescriptorHeap_1409C1EC0* const h3 = pDevice->pB48;
    DescriptorHeap_1409C1EC0* const h2 = pDevice->pB18;
    DescriptorHeap_1409C1EC0* const h1 = pDevice->pB08;
    HeapRef_1409C1EC0 h0;
    h0.pHeap = pDevice->pAF8;
    const Group_1409C1EC0* const p = pRoot->pGroups;
    const unsigned int n = pRoot->nGroups;
    pGroups = p;
    nGroups = n;
    DescriptorHeap_1409C1EC0* aHeaps[4] = { h0.pHeap, h1, h2, h3 };
    sub_00000001409C6A70((Slots_1409C6A70*)&tSlots);
    for (unsigned int i = 0; i < nGroups; ++i)
    {
        const Group_1409C1EC0& tGroup = pGroups[i];
        for (unsigned int j = 0; j < tGroup.nItems; ++j)
        {
            const Item_1409C1EC0& tItem = tGroup.pItems[j];
            if (tItem.nCount != 0xFFFFFFFF)
                tSlots.Resize(tSlots.nBase + tItem.nCount, aHeaps[tItem.nHeap]);
        }
    }
    pD8 = nullptr;
    pE0 = nullptr;
}
