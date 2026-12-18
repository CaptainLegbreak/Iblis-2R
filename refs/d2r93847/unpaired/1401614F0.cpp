// Source/D2Client/UI/Widgets/InventoryItemManager.cpp
// Calls 0x14014AF20 on the controller manager for the local player with 7 and -1. Written from the disassembly.

struct ControllerManager;

ControllerManager* sub_0000000140144640();   // 0x0000000140144640
int sub_000000014008B2D0();   // 0x000000014008B2D0
void sub_000000014014AF20(ControllerManager* pManager, int nPlayerId, int nValue, int nIndex);   // 0x000000014014AF20

// 0x00000001401614F0
void sub_00000001401614F0()
{
    ControllerManager* pManager = sub_0000000140144640();
    sub_000000014014AF20(pManager, sub_000000014008B2D0(), 7, -1);
}
