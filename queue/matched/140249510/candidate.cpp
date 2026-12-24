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
    char p08[0x40];
    int nQuantity;                          // 0x40
};
D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same objects under the type names this unit uses
int sub_000000014023D330(D2UnitStrc* pUnit);   // 0x000000014023D330
// iblis: differs the same objects under the type names this unit uses
int sub_0000000140241570(D2InventoryStrc* pInventory, D2UnitStrc** ppItem, int* pBodyLoc, int* pLeftHand);   // 0x0000000140241570
// iblis: differs the same objects under the type names this unit uses
D2UnitStrc* sub_00000001402494A0(D2InventoryStrc* pInventory, int nBodyLoc);   // 0x00000001402494A0
// iblis: differs the same objects under the type names this unit uses
int IsA(D2UnitStrc* pItem, int nItemType);   // 0x000000014022CD00
// iblis: differs the same objects under the type names this unit uses
int sub_0000000140228C10(D2UnitStrc* pItem);   // 0x0000000140228C10
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer);   // 0x000000014020E7C0

__forceinline int IsThrowable(D2UnitStrc* pItem)
{
    int bResult = sub_0000000140228C10(pItem);
    if (!bResult)
        bResult = STATLIST_UnitGetItemStatOrSkillStatValue(pItem, 125, 0);
    return bResult;
}

// SKILLS_CheckSkillQuantity (1.14d 0x00647640, body from Iblis-Codex): whether the unit has what the skill uses up: charges of its own, or
// a weapon to throw or swing in the right hand.
// 0x0000000140249510
int sub_0000000140249510(D2UnitStrc* pUnit, D2SkillStrc* pSkill)
{
    if (!pUnit || !pSkill)
        return 0;
    D2InventoryStrc* pInventory = sub_0000000140236970(pUnit);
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
        if (sub_000000014023D330(pUnit))
        {
            if (sub_0000000140241570(pInventory, &pItem, &nBodyLoc, &bLeftHand))
            {
                D2UnitStrc* pWeapon;
                if (!bLeftHand)
                    pWeapon = sub_00000001402494A0(pInventory, nBodyLoc);
                else
                    pWeapon = pItem;
                if (pWeapon)
                    bResult = IsThrowable(pWeapon);
            }
        }
        else
        {
            if (sub_0000000140241570(pInventory, &pItem, &nBodyLoc, &bLeftHand) && bLeftHand)
                bResult = IsThrowable(pItem);
        }
        return bResult;
    case 4:
        bResult = 0;
        if (!pInventory)
            return 0;
        if (sub_0000000140241570(pInventory, &pItem, &nBodyLoc, &bLeftHand))
        {
            if (bLeftHand)
            {
                D2UnitStrc* pOtherItem = sub_00000001402494A0(pInventory, nBodyLoc);
                if (pOtherItem)
                    bResult = IsThrowable(pOtherItem);
            }
            else
                bResult = IsThrowable(pItem);
        }
        return bResult;
    case 5:
        if (!pInventory || !sub_000000014023D330(pUnit))
            return 0;
        bResult = 0;
        if (sub_0000000140241570(pInventory, &pItem, &nBodyLoc, &bLeftHand))
        {
            if (bLeftHand)
            {
                D2UnitStrc* pOtherItem = sub_00000001402494A0(pInventory, nBodyLoc);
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
