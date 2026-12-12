char* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const bool* pValue);   // 0x00000001400780C0

// 0x0000000140158AD0
void sub_0000000140158AD0()
{
    char* pOwner = sub_000000014028B4C0();
    bool bValue = false;
    sub_00000001400780C0(pOwner + 0x568, &bValue);
}
