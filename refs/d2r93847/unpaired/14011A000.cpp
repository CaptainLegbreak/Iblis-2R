// Skill hotkey 1 (0x14011A000), Source/D2Client (Quick Cast)
// D2R-only (quality of life: Quick Cast). A skill hotkey (slot 1) pressed: unless input is blocked, the local
// player is dead or panel 3 is up, with the Quick Cast setting on the slot's skill is cast at once (unless the
// controller manager is busy with it); otherwise the slot's skill is only selected, the classic behaviour.

struct ControllerManager;
struct D2SettingStrc;

int sub_000000014008D3D0();   // 0x000000014008D3D0
int sub_000000014008B2D0();   // 0x000000014008B2D0
bool sub_0000000140099B60(int nPlayerId);   // 0x0000000140099B60
bool sub_00000001400CE500(int nPanel);   // 0x00000001400CE500
int sub_0000000140117D20(int nSlot);   // 0x0000000140117D20
D2SettingStrc* sub_00000001400E1C60();   // 0x00000001400E1C60
int sub_0000000140D2E490(D2SettingStrc* pSetting);   // 0x0000000140D2E490
ControllerManager* sub_0000000140144640();   // 0x0000000140144640
bool sub_000000014014A970(ControllerManager* pManager, int nId);   // 0x000000014014A970
void sub_0000000140122F30(int nSlot, bool bQuickCast);   // 0x0000000140122F30
void sub_0000000140118D50(int nHandle, int nArg);   // 0x0000000140118D50

// 0x000000014011A000
void sub_000000014011A000_UseSkillHotkey1()
{
    if (sub_000000014008D3D0() || sub_0000000140099B60(sub_000000014008B2D0()) || sub_00000001400CE500(3))
    {
        return;
    }

    const int nSkill = sub_0000000140117D20(1);
    if (sub_0000000140D2E490(sub_00000001400E1C60()))
    {
        ControllerManager* pManager = sub_0000000140144640();
        if (!sub_000000014014A970(pManager, nSkill))
        {
            sub_0000000140122F30(1, true);
            return;
        }
    }

    sub_0000000140118D50(1, 0);
}
