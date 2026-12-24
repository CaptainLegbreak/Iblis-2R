// Detaches from the owning system (unregistering the handle first), then finishes the base shutdown.
struct List_140B19870;
struct Link_140B19870;
void sub_0000000140B19870(List_140B19870* pList, Link_140B19870* pLink, void* pContext);   // 0x0000000140B19870
void sub_0000000140B00860(void* pObject);   // 0x0000000140B00860

struct sub_0000000140AFC530_Object
{
    char unk0x00[0x18];   // +0x00
    char* pOwner;         // +0x18
    char unk0x20[0x18];   // +0x20
    char aHandle[0x08];   // +0x38
};

// 0x0000000140AFC530
void sub_0000000140AFC530(sub_0000000140AFC530_Object* pObject)
{
    if (pObject->pOwner)
        sub_0000000140B19870((List_140B19870*)(pObject->pOwner + 0x478), (Link_140B19870*)pObject->aHandle, 0);
    pObject->pOwner = nullptr;
    sub_0000000140B00860(pObject);
}
