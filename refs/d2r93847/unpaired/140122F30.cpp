// Quick Cast: cast a skill hotkey's skill (0x140122F30), D2Client
// D2R-only (quality of life: Quick Cast). Unless 0x1400CC1E0 blocks it, the controller manager casts the local
// player's skill from a hotkey slot; bPressed is true on key down and false on key up.

struct ControllerManager;

bool sub_00000001400CC1E0();   // 0x00000001400CC1E0
int sub_000000014008B2D0();   // 0x000000014008B2D0
ControllerManager* sub_0000000140144640();   // 0x0000000140144640
void sub_0000000140145680(ControllerManager* pManager, int nPlayerId, int nSlot, bool bPressed);   // 0x0000000140145680

// 0x0000000140122F30
void sub_0000000140122F30(int nSlot, bool bPressed)
{
    if (sub_00000001400CC1E0())
    {
        return;
    }

    const int nPlayerId = sub_000000014008B2D0();
    ControllerManager* pManager = sub_0000000140144640();
    sub_0000000140145680(pManager, nPlayerId, nSlot, bPressed);
}
