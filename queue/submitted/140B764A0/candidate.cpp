// Detaches from the owning system (unregistering the handle first), then finishes the base shutdown.
void sub_0000000140B937E0(void* pRegistry, void* pHandle, int nFlags);   // 0x0000000140B937E0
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
        sub_0000000140B937E0(pObject->pOwner + 0x478, pObject->aHandle, 0);
    pObject->pOwner = nullptr;
    sub_0000000140B7A7D0(pObject);
}
