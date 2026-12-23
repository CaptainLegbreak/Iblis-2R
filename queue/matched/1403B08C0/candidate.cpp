int SKILLS_CanUseWeaponAmmo(void* pItem);   // 0x00000001403AFED0
struct Unit;
void sub_0000000140383C10(void* game,Unit* player);   // 0x0000000140383C10
void PLRMODE_BreakDepletedWeapons(void* pOwner, void* pItem);   // 0x0000000140383D30

// 0x00000001403B08C0
int sub_00000001403B08C0(void* pOwner, void* pItem)
{
    if (!SKILLS_CanUseWeaponAmmo(pItem))
    {
        sub_0000000140383C10(pOwner, (Unit*)pItem);
        PLRMODE_BreakDepletedWeapons(pOwner, pItem);
        return 0;
    }
    return 1;
}
