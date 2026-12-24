int SKILLS_CanUseWeaponAmmo(void* pItem);   // 0x0000000140364200
struct Unit;
void sub_00000001403383A0(void* game,Unit* player);   // 0x00000001403383A0
void PLRMODE_BreakDepletedWeapons(void* pOwner, void* pItem);   // 0x00000001403384C0

// 0x0000000140364C30
int sub_0000000140364C30(void* pOwner, void* pItem)
{
    if (!SKILLS_CanUseWeaponAmmo(pItem))
    {
        sub_00000001403383A0(pOwner, (Unit*)pItem);
        PLRMODE_BreakDepletedWeapons(pOwner, pItem);
        return 0;
    }
    return 1;
}
