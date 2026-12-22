// Shows the two marker entities (flags 1 and 9) in the scene, then queues the second one's model in the target:
// into its single slot when the owner is in single mode, otherwise as the next entry of its list.
struct Handle_140980790;
struct Scene_140980790;
void sub_0000000140980790(Handle_140980790* pHandle, Scene_140980790* pScene, unsigned char nFlags);   // 0x0000000140980790
// iblis: differs the third argument is a flag byte (callers pass 1 and 9); the verified body only compares and stores it
struct Entity_1408DD1F0
{
    Handle_140980790* pHandle;                  // 0x00 (the entity itself is the handle)
    void* pModel;                               // 0x08
    char unk0x10[0xB0 - 0x10];
};
struct Owner_1408DD1F0
{
    char unk0x00[0x08];
    Entity_1408DD1F0* pEntities;                // 0x08
    unsigned int nFirst;                        // 0x10
    unsigned int nSecond;                       // 0x14
    bool bSingle;                               // 0x18
};
struct Slot_1408DD1F0
{
    void* pModel;                               // 0x00
    char unk0x08[0x09];
    unsigned char nState;                       // 0x11
    char unk0x12[0x30 - 0x12];
    void Set(void* p)
    {
        pModel = p;
        if (nState == 2)
            nState = 3;
        else
            nState = 1;
    }
};
struct Target_1408DD1F0
{
    unsigned int nCount;                        // 0x00
    char unk0x04[0x0C];
    Slot_1408DD1F0* pCurrent;                   // 0x10
    char unk0x18[0x18];
    Slot_1408DD1F0 aSlots[8];                   // 0x30
    Slot_1408DD1F0 tSingle;                     // 0x1B0
};
// 0x00000001408DD1F0
void sub_00000001408DD1F0(Owner_1408DD1F0* pOwner, Scene_140980790* pScene, Target_1408DD1F0* pTarget)
{
    sub_0000000140980790(reinterpret_cast<Handle_140980790*>(&pOwner->pEntities[pOwner->nFirst]), pScene, 1);
    sub_0000000140980790(reinterpret_cast<Handle_140980790*>(&pOwner->pEntities[pOwner->nSecond]), pScene, 9);
    void* pModel = pOwner->pEntities[pOwner->nSecond].pModel;
    if (pOwner->bSingle)
    {
        if (!pTarget->pCurrent)
            pTarget->pCurrent = &pTarget->tSingle;
        pTarget->tSingle.Set(pModel);
    }
    else
    {
        pTarget->aSlots[pTarget->nCount++].Set(pModel);
    }
}
