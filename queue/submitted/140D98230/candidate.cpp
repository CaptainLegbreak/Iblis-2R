struct Child_140D98230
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
    virtual int Update();    // slot 10 (0x50)
    char pad08[0x4C - 0x08];
    unsigned int nFlags;     // 0x4C
};

struct Owner_140D98230
{
    char pad00[0x88];
    int nCount;                         // 0x88
    char pad8C[4];
    Child_140D98230* pChildren[0x10];   // 0x90
    char padTail[0x114 - 0x110];
    unsigned int nFlags;                // 0x114
};

// Runs each child's Update (vtable slot 10) and stops at the first non-zero result; children that finish get flag 0x40
// and lose 0x80 and 0x10, then the owner loses flag 0x400. No first child returns 0x24.
// 0x0000000140D98230
int sub_0000000140D98230(Owner_140D98230* pOwner)
{
    Child_140D98230** ppChild = pOwner->pChildren;
    if (!*ppChild)
    {
        return 0x24;
    }
    for (int i = 0; i < pOwner->nCount; ++i, ++ppChild)
    {
        int nResult = (*ppChild)->Update();
        if (nResult)
        {
            return nResult;
        }
        (*ppChild)->nFlags &= ~0x80u;
        (*ppChild)->nFlags &= ~0x10u;
        (*ppChild)->nFlags |= 0x40;
    }
    pOwner->nFlags &= ~0x400u;
    return 0;
}
