// Sends the same item to the owner's two lists, with flags 9 and 1.
void sub_000000014090DBF0(void* pList, void* pItem, char nFlags);   // 0x000000014090DBF0

struct sub_0000000140936F90_Owner
{
    char unk0x00[0x28];   // +0x00
    void* pSecond;        // +0x28
    char unk0x30[0x08];   // +0x30
    void* pFirst;         // +0x38
};

struct sub_0000000140936F90_Object
{
    void* unk0x00;                          // +0x00
    sub_0000000140936F90_Owner* pOwner;     // +0x08
};

// 0x0000000140936F90
void sub_0000000140936F90(sub_0000000140936F90_Object* pObject, void* pItem)
{
    sub_000000014090DBF0(pObject->pOwner->pFirst, pItem, 9);
    sub_000000014090DBF0(pObject->pOwner->pSecond, pItem, 1);
}
