// D2R-only: runs the D2RCore-redirected call on the object, then 0x1408E8E90 when the state at +0x8C is 2 or more,
// else 0x1408E8CD0. Written from the disassembly.

struct sub_00000001408E8CA0_Self
{
    char _unk0x00[0x8C];
    int nState;                                      // +0x8C
};

void sub_0000000143E2B83E_Unknown(sub_00000001408E8CA0_Self* pSelf);
void sub_00000001408E8E90(sub_00000001408E8CA0_Self* pSelf);   // 0x00000001408E8E90
void sub_00000001408E8CD0(sub_00000001408E8CA0_Self* pSelf);   // 0x00000001408E8CD0

// 0x00000001408E8CA0
void sub_00000001408E8CA0(sub_00000001408E8CA0_Self* pSelf)
{
    sub_0000000143E2B83E_Unknown(pSelf);
    if (pSelf->nState >= 2)
    {
        sub_00000001408E8E90(pSelf);
    }
    else
    {
        sub_00000001408E8CD0(pSelf);
    }
}
