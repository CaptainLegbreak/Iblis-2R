// 0x0000000140D37CC0  when the node is attached, copies its position and value into the owner and hands them to
// 0x1405F4730; then, when enabled, calls slot 0x10 on every enabled child

struct sub_0000000140D37CC0_Vec3
{
    float x;
    float y;
    float z;
};

struct sub_0000000140D37CC0_Owner
{
    char _unk0x000[0xD40];
    sub_0000000140D37CC0_Vec3 vPosition;       // +0xD40
    float fValue;                              // +0xD4C
    float fScale;                              // +0xD50
    char _unk0xD54[0xFC];
    int nHandle;                               // +0xE50
};

struct sub_0000000140D37CC0_Node
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Update();                     // +0x10

    char _unk0x08[0x48];
    bool bEnabled;                             // +0x50
    sub_0000000140D37CC0_Node** ppChildren;    // +0x58
    unsigned long long nChildren;              // +0x60
    char _unk0x68[0x20];
    float fValue;                              // +0x88
    sub_0000000140D37CC0_Vec3 vPosition;       // +0x8C
    char _unk0x98[0x20];
    bool bAttached;                            // +0xB8
    sub_0000000140D37CC0_Owner* pOwner;        // +0xC0
};

void sub_00000001405F4730(int nHandle, sub_0000000140D37CC0_Vec3* pPosition, float fValue, float fScale);   // 0x00000001405F4730

// 0x0000000140D37CC0
void sub_0000000140D37CC0(sub_0000000140D37CC0_Node* pNode)
{
    if (pNode->bAttached)
    {
        sub_0000000140D37CC0_Owner* pOwner = pNode->pOwner;
        float fValue = pNode->fValue;
        pOwner->vPosition = pNode->vPosition;
        pOwner->fValue = fValue;
        sub_00000001405F4730(pOwner->nHandle, &pOwner->vPosition, fValue, pOwner->fScale);
    }
    if (pNode->bEnabled)
    {
        sub_0000000140D37CC0_Node** ppChild = pNode->ppChildren;
        sub_0000000140D37CC0_Node** ppEnd = ppChild + pNode->nChildren;
        for (; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->bEnabled)
            {
                (*ppChild)->Update();
            }
        }
    }
}
