// 0x000000014018DD60  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): acts on a controller slot: when 0x140077E10 allows and the controller manager has
// both of the slot's ids (0x140144130, 0x1401440D0, neither -1), through 0x14018DDE0 with the second; otherwise
// through 0x1400F1900 with the slot.

struct TargetingController;
struct ControllerManager;

bool sub_0000000140077E10();   // 0x0000000140077E10
ControllerManager* sub_0000000140144640();   // 0x0000000140144640
int sub_0000000140144130(ControllerManager* pManager, int nSlot);   // 0x0000000140144130
int sub_00000001401440D0(ControllerManager* pManager, int nSlot);   // 0x00000001401440D0
void sub_000000014018DDE0(TargetingController* pController, int nId);   // 0x000000014018DDE0
void sub_00000001400F1900(int nSlot);   // 0x00000001400F1900

// 0x000000014018DD60
void sub_000000014018DD60(TargetingController* pController, int nSlot)
{
    if (sub_0000000140077E10())
    {
        ControllerManager* pManager = sub_0000000140144640();
        if (sub_0000000140144130(pManager, nSlot) != -1 && sub_00000001401440D0(pManager, nSlot) != -1)
        {
            sub_000000014018DDE0(pController, sub_00000001401440D0(pManager, nSlot));
            return;
        }
    }

    sub_00000001400F1900(nSlot);
}
