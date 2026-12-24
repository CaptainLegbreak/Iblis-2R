// 0x00000001409C4EE0  links two objects: optional flush, then a virtual call on the owner's interface, then registers each side's handle

struct Interface_1409C4EE0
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

struct Resource_1409BC690
{
    char _unk0x00[0x8];
    void* pData;                                     // +0x08
};

struct Item_1409C4EE0
{
    void* pUnk00;
    void* pNative;                                   // +0x08
    char aUnk10[0x50];
    Resource_1409BC690* pHandle;                       // +0x60
};

struct Owner_1409C4EE0
{
    char aUnk00[0x30];
    Interface_1409C4EE0* pInterface;                 // +0x30
    char aUnk38[0x08];
    void* pPending;                                  // +0x40
    char aUnk48[0x10];
    void* pRegistry;                                 // +0x58
};

void sub_00000001409C4B20(char* pOwner);   // 0x00000001409C4B20
void sub_00000001409ABE20(void* pRegistry, Resource_1409BC690* pHandle);   // 0x00000001409ABE20

// 0x00000001409C4EE0
void sub_00000001409C4EE0(Owner_1409C4EE0* pOwner, Item_1409C4EE0* pFirst, Item_1409C4EE0* pSecond)
{
    if (pOwner->pPending)
        sub_00000001409C4B20((char*)pOwner);
    pOwner->pInterface->Connect(pSecond->pNative, pFirst->pNative);
    Resource_1409BC690* pHandle = pFirst->pHandle;
    if (pHandle && pHandle->pData)
        sub_00000001409ABE20(pOwner->pRegistry, pHandle);
    pHandle = pSecond->pHandle;
    if (pHandle && pHandle->pData)
        sub_00000001409ABE20(pOwner->pRegistry, pHandle);
}
