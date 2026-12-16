// 0x0000000140A37BD0  links two objects: optional flush, then a virtual call on the owner's interface, then registers each side's handle

struct Interface_140A37BD0
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Connect(void* pLeft, void* pRight);  // +0x88
};

struct Resource_140A2F2A0
{
    char _unk0x00[0x8];
    void* pData;                                     // +0x08
};

struct Item_140A37BD0
{
    void* pUnk00;
    void* pNative;                                   // +0x08
    char aUnk10[0x50];
    Resource_140A2F2A0* pHandle;                       // +0x60
};

struct Owner_140A37BD0
{
    char aUnk00[0x30];
    Interface_140A37BD0* pInterface;                 // +0x30
    char aUnk38[0x08];
    void* pPending;                                  // +0x40
    char aUnk48[0x10];
    void* pRegistry;                                 // +0x58
};

void sub_0000000140A37810(char* pOwner);   // 0x0000000140A37810
void sub_0000000140A1EA30(void* pRegistry, Resource_140A2F2A0* pHandle);   // 0x0000000140A1EA30

// 0x0000000140A37BD0
void sub_0000000140A37BD0(Owner_140A37BD0* pOwner, Item_140A37BD0* pFirst, Item_140A37BD0* pSecond)
{
    if (pOwner->pPending)
        sub_0000000140A37810((char*)pOwner);
    pOwner->pInterface->Connect(pSecond->pNative, pFirst->pNative);
    Resource_140A2F2A0* pHandle = pFirst->pHandle;
    if (pHandle && pHandle->pData)
        sub_0000000140A1EA30(pOwner->pRegistry, pHandle);
    pHandle = pSecond->pHandle;
    if (pHandle && pHandle->pData)
        sub_0000000140A1EA30(pOwner->pRegistry, pHandle);
}
