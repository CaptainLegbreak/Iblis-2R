// D2R-only: in input mode 1 resets the panel's selection first, then updates it. Written from the disassembly.

int sub_00000001400D3480();   // 0x00000001400D3480
void sub_00000001414E48E0(void* pPanel, int nIndex);   // 0x00000001414E48E0
void sub_0000000143E2B83E_Unknown(void* pPanel);

// 0x00000001414E48B0
void sub_00000001414E48B0(void* pPanel)
{
    if (sub_00000001400D3480() == 1)
    {
        sub_00000001414E48E0(pPanel, 0);
    }
    sub_0000000143E2B83E_Unknown(pPanel);
}
