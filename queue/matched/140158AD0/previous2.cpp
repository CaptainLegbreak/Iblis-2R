char* Events();   // 0x000000014028B4C0
void Notify(char* pTarget, const bool* pValue);   // 0x00000001400780C0

// 0x0000000140158AD0
void sub_0000000140158AD0()
{
    char* pOwner = Events();
    bool bValue = false;
    Notify(pOwner + 0x568, &bValue);
}
