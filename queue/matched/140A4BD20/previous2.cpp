struct Unit_A4BD20
{
    char pad0[0x90];
    void* p90;
};

void Dispatch(Unit_A4BD20* pThis, void* p90, int a, int b, int c, int d, void* e);   // 0x0000000140A57B50

// 0x0000000140A4BD20
void sub_0000000140A4BD20(Unit_A4BD20* pThis, int a, int b, int c, int d, void* e)
{
    Dispatch(pThis, pThis->p90, a, b, c, d, e);
}
