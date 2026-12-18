// Returns the address of the global 0x142886F10.

struct D2ControllerStateArray
{
    char _unk0x00[0x08];
};

extern D2ControllerStateArray g_0000000142886F10;   // 0x0000000142886F10

// 0x000000014120FA80
D2ControllerStateArray* sub_000000014120FA80()
{
    return &g_0000000142886F10;
}
