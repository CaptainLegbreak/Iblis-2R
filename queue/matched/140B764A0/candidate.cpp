// Detaches from the owning system (unregistering the handle first), then finishes the base shutdown.
struct List_140B937E0;
struct Link_140B937E0;
void sub_0000000140B937E0(List_140B937E0* pList, Link_140B937E0* pLink, void* pContext);   // 0x0000000140B937E0
void sub_0000000140B7A7D0(void* pObject);   // 0x0000000140B7A7D0

struct sub_0000000140B764A0_Object
{
    char unk0x00[0x18];   // +0x00
    char* pOwner;         // +0x18
    char unk0x20[0x18];   // +0x20
    char aHandle[0x08];   // +0x38
};

// 0x0000000140B764A0
void sub_0000000140B764A0(sub_0000000140B764A0_Object* pObject)
{
    if (pObject->pOwner)
        sub_0000000140B937E0((List_140B937E0*)(pObject->pOwner + 0x478), (Link_140B937E0*)pObject->aHandle, 0);
    pObject->pOwner = nullptr;
    sub_0000000140B7A7D0(pObject);
}
