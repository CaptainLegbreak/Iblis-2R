struct Item_1407AB9A0
{
    char aData[0x20];   // 0x00
};

struct Owner_1407AB9A0
{
    char pad_0000[0x8];   // 0x00
    void* pTarget;        // 0x08
};

void sub_00000001407AD0A0(void* pTarget, Item_1407AB9A0* pItem, int nFlags);   // 0x00000001407AD0A0

// 0x00000001407AB9A0
void sub_00000001407AB9A0(Owner_1407AB9A0* pOwner, Item_1407AB9A0* pItems, int nCount)
{
    void* pTarget = pOwner->pTarget;
    for (int i = 0; i < nCount; i++)
    {
        sub_00000001407AD0A0(pTarget, pItems, 0);
        pItems++;
    }
}
