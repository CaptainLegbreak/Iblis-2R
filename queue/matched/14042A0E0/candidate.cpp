struct sub_000000014042A0E0Unit
{
    char pad0[0x124];
    unsigned int dwFlags;
};

void sub_0000000140225930(sub_000000014042A0E0Unit* pUnit, int nValue);   // 0x0000000140225930

// 0x000000014042A0E0
int sub_000000014042A0E0(void* pThis, sub_000000014042A0E0Unit* pUnit)
{
    if (pUnit)
        pUnit->dwFlags &= ~0xEu;
    sub_0000000140225930(pUnit, 1);
    return 1;
}
