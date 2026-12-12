struct Item_14081CAC0
{
    char aData[0x20];   // 0x00
};

struct Owner_14081CAC0
{
    char pad_0000[0x8];   // 0x00
    void* pTarget;        // 0x08
};

void sub_000000014081E1C0(void* pTarget, Item_14081CAC0* pItem, int nFlags);   // 0x000000014081E1C0

// 0x000000014081CAC0
void sub_000000014081CAC0(Owner_14081CAC0* pOwner, Item_14081CAC0* pItems, int nCount)
{
    void* pTarget = pOwner->pTarget;
    for (int i = 0; i < nCount; i++)
    {
        sub_000000014081E1C0(pTarget, pItems, 0);
        pItems++;
    }
}
