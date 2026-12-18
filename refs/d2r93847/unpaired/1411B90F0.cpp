// Releases the +0x60 handle through slot 4 of the owner's object (self->+0->+0) and clears it. Written from the
// disassembly.

struct sub_00000001411B90F0_Object;

struct sub_00000001411B90F0_ObjectVTable
{
    void* aUnknown[4];
    void (*pfRelease)(sub_00000001411B90F0_Object* pThis, void* pHandle);   // +0x20
};

struct sub_00000001411B90F0_Object
{
    const sub_00000001411B90F0_ObjectVTable* pVTable;
};

struct sub_00000001411B90F0_Owner
{
    sub_00000001411B90F0_Object* pObject;            // +0x00
};

struct sub_00000001411B90F0_Self
{
    sub_00000001411B90F0_Owner* pOwner;              // +0x00
    char _unk0x08[0x58];
    void* pHandle;                                   // +0x60
};

// 0x00000001411B90F0
void sub_00000001411B90F0(sub_00000001411B90F0_Self* pSelf)
{
    if (pSelf->pHandle)
    {
        pSelf->pOwner->pObject->pVTable->pfRelease(pSelf->pOwner->pObject, pSelf->pHandle);
        pSelf->pHandle = nullptr;
    }
}
