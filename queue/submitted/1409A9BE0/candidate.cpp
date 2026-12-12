// Sends the same item to the owner's two lists, with flags 9 and 1.
void sub_0000000140980790(void* pList, void* pItem, char nFlags);   // 0x0000000140980790

struct sub_00000001409A9BE0_Owner
{
    char unk0x00[0x28];   // +0x00
    void* pSecond;        // +0x28
    char unk0x30[0x08];   // +0x30
    void* pFirst;         // +0x38
};

struct sub_00000001409A9BE0_Object
{
    void* unk0x00;                          // +0x00
    sub_00000001409A9BE0_Owner* pOwner;     // +0x08
};

// 0x00000001409A9BE0
void sub_00000001409A9BE0(sub_00000001409A9BE0_Object* pObject, void* pItem)
{
    sub_0000000140980790(pObject->pOwner->pFirst, pItem, 9);
    sub_0000000140980790(pObject->pOwner->pSecond, pItem, 1);
}
