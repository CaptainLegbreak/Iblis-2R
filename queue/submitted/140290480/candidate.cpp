struct D2InventoryStrc;
struct D2UnitStrc;
struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
    char p02[0x26];
    unsigned char nFlags28;                 // 0x28
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    char p08[0x38];
    int nQuantity;                          // 0x40
};
D2InventoryStrc* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs the same objects under the type names this unit uses
int sub_0000000140284320(D2UnitStrc* pUnit);   // 0x0000000140284320
// iblis: differs the same objects under the type names this unit uses
int sub_00000001402884A0(D2InventoryStrc* pInventory, D2UnitStrc** ppItem, int* pBodyLoc, int* pLeftHand);   // 0x00000001402884A0
// iblis: differs the same objects under the type names this unit uses
D2UnitStrc* sub_0000000140290410(D2InventoryStrc* pInventory, int nBodyLoc);   // 0x0000000140290410
// iblis: differs the same objects under the type names this unit uses
int IsA(D2UnitStrc* pItem, int nItemType);   // 0x0000000140273980
// iblis: differs the same objects under the type names this unit uses
int sub_000000014026FA00(D2UnitStrc* pItem);   // 0x000000014026FA00
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer);   // 0x0000000140254600

__forceinline int IsThrowable(D2UnitStrc* pItem)
{
    int bResult = sub_000000014026FA00(pItem);
    if (!bResult)
        bResult = STATLIST_UnitGetItemStatOrSkillStatValue(pItem, 125, 0);
    return bResult;
}

// SKILLS_CheckSkillQuantity (1.14d 0x00647640, body from Iblis-Codex): whether the unit has what the skill uses up: charges of its own, or
// a weapon to throw or swing in the right hand.
// 0x0000000140290480
int sub_0000000140290480(D2UnitStrc* pUnit, D2SkillStrc* pSkill)
{
    if (!pUnit || !pSkill)
        return 0;
    D2InventoryStrc* pInventory = sub_000000014027D6D0(pUnit);
    D2SkillsTxt* pSkillsTxt = pSkill->pSkillsTxt;
    if (pSkillsTxt && (pSkillsTxt->nFlags28 & 0x10))
    {
        if (!pInventory)
            return 0;
        return pSkill->nQuantity > 0;
    }
    D2UnitStrc* pItem;
    int nBodyLoc;
    int bLeftHand;
    int bResult;
    switch (pSkillsTxt->nSkillId)
    {
    case 2:
        bResult = 0;
        if (!pInventory)
            return 0;
        if (sub_0000000140284320(pUnit))
        {
            if (sub_00000001402884A0(pInventory, &pItem, &nBodyLoc, &bLeftHand))
            {
                D2UnitStrc* pWeapon;
                if (!bLeftHand)
                    pWeapon = sub_0000000140290410(pInventory, nBodyLoc);
                else
                    pWeapon = pItem;
                if (pWeapon)
                    bResult = IsThrowable(pWeapon);
            }
        }
        else
        {
            if (sub_00000001402884A0(pInventory, &pItem, &nBodyLoc, &bLeftHand) && bLeftHand)
                bResult = IsThrowable(pItem);
        }
        return bResult;
    case 4:
        bResult = 0;
        if (!pInventory)
            return 0;
        if (sub_00000001402884A0(pInventory, &pItem, &nBodyLoc, &bLeftHand))
        {
            if (bLeftHand)
            {
                D2UnitStrc* pOtherItem = sub_0000000140290410(pInventory, nBodyLoc);
                if (pOtherItem)
                    bResult = IsThrowable(pOtherItem);
            }
            else
                bResult = IsThrowable(pItem);
        }
        return bResult;
    case 5:
        if (!pInventory || !sub_0000000140284320(pUnit))
            return 0;
        bResult = 0;
        if (sub_00000001402884A0(pInventory, &pItem, &nBodyLoc, &bLeftHand))
        {
            if (bLeftHand)
            {
                D2UnitStrc* pOtherItem = sub_0000000140290410(pInventory, nBodyLoc);
                if (pOtherItem)
                    bResult = IsA(pOtherItem, 45);
            }
            else
                bResult = IsA(pItem, 45);
        }
        return bResult;
    }
    return 1;
}
