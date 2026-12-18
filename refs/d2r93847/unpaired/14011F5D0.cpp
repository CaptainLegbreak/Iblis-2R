// Quick Cast: release the held quick cast (0x14011F5D0), D2Client
// D2R-only (quality of life: Quick Cast). With the Quick Cast setting on (and 0x140077E10 not blocking), ends the
// quick cast of the slot the controller manager holds for the local player; true when there was one.

struct ControllerManager;
struct D2SettingStrc;

bool sub_0000000140077E10();   // 0x0000000140077E10
D2SettingStrc* sub_00000001400E1C60();   // 0x00000001400E1C60
int sub_0000000140D2E490(D2SettingStrc* pSetting);   // 0x0000000140D2E490
ControllerManager* sub_0000000140144640();   // 0x0000000140144640
int sub_000000014008B2D0();   // 0x000000014008B2D0
int sub_0000000140144130(ControllerManager* pManager, int nSlot);   // 0x0000000140144130
void sub_0000000140122F30(int nSlot, bool bPressed);   // 0x0000000140122F30

// 0x000000014011F5D0
bool sub_000000014011F5D0()
{
    if (sub_0000000140077E10() || !sub_0000000140D2E490(sub_00000001400E1C60()))
    {
        return false;
    }

    ControllerManager* pManager = sub_0000000140144640();
    const int nSlot = sub_0000000140144130(pManager, sub_000000014008B2D0());
    if (nSlot == -1)
    {
        return false;
    }

    sub_0000000140122F30(nSlot, false);
    return true;
}
