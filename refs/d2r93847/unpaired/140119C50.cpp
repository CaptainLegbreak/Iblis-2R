// Unless 0x14008D3D0 is set or 0x140099B60 holds for the local player, runs 0x1400CDE00(14, true). Written from the
// disassembly.

int sub_000000014008D3D0();   // 0x000000014008D3D0
int sub_000000014008B2D0();   // 0x000000014008B2D0
bool sub_0000000140099B60(int nPlayerId);   // 0x0000000140099B60
void sub_00000001400CDE00(int nId, bool bValue);   // 0x00000001400CDE00

// 0x0000000140119C50
void sub_0000000140119C50()
{
    if (!sub_000000014008D3D0() && !sub_0000000140099B60(sub_000000014008B2D0()))
        sub_00000001400CDE00(14, true);
}
