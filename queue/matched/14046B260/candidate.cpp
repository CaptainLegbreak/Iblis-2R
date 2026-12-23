int SKILLS_CanUseWeaponAmmo(void* pItem);   // 0x00000001403AFED0
struct Unit;
void sub_0000000140383C10(void* game,Unit* player);   // 0x0000000140383C10
void PLRMODE_BreakDepletedWeapons(void* pOwner, void* pItem);   // 0x0000000140383D30

// 0x000000014046B260
int sub_000000014046B260(void* pOwner, void* pItem)
{
    if (!SKILLS_CanUseWeaponAmmo(pItem))
    {
        sub_0000000140383C10(pOwner, (Unit*)pItem);
        PLRMODE_BreakDepletedWeapons(pOwner, pItem);
        return 0;
    }
    return 1;
}
