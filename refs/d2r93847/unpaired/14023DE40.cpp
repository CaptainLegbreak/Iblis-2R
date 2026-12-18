// D2R-only (BankPanel.cpp): refreshes the panel, then updates it for the local player. Written from the disassembly.

struct D2UnitStrc;
struct BankPanel;

void sub_000000014023D320(BankPanel* pPanel);   // 0x000000014023D320
int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
void sub_0000000143E2B2F2_Unknown(BankPanel* pPanel, D2UnitStrc* pPlayer);

// 0x000000014023DE40
void sub_000000014023DE40(BankPanel* pPanel)
{
    sub_000000014023D320(pPanel);
    sub_0000000143E2B2F2_Unknown(pPanel, sub_000000014009A480(sub_000000014008B2D0()));
}
