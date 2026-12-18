// Sets flag 0x42 (0x14008DAB0 with true), then refreshes the local player through 0x1400F1C70 and 0x1400F15C0.
// Written from the disassembly.

void sub_000000014008DAB0(int nFlag, bool bValue);   // 0x000000014008DAB0
int sub_000000014008B2D0();   // 0x000000014008B2D0
void sub_00000001400F1C70(int nPlayerId);   // 0x00000001400F1C70
void sub_00000001400F15C0(int nPlayerId);   // 0x00000001400F15C0

// 0x000000014011C1D0
void sub_000000014011C1D0()
{
    sub_000000014008DAB0(0x42, true);
    sub_00000001400F1C70(sub_000000014008B2D0());
    sub_00000001400F15C0(sub_000000014008B2D0());
}
