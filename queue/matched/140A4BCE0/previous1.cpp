struct Unit_A4BCE0
{
    char pad0[0x90];
    void* p90;
};

void sub_0000000140A57A90(Unit_A4BCE0* pThis, void* p90, int a, int b, int c, int d, void* e);   // 0x0000000140A57A90

// 0x0000000140A4BCE0
void sub_0000000140A4BCE0(Unit_A4BCE0* pThis, int a, int b, int c, int d, void* e)
{
    sub_0000000140A57A90(pThis, pThis->p90, a, b, c, d, e);
}
