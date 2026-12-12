struct sub_00000001404757B0Unit
{
    char pad0[0x124];
    unsigned int dwFlags;
};

void sub_000000014026C7B0(sub_00000001404757B0Unit* pUnit, int nValue);   // 0x000000014026C7B0

// 0x00000001404757B0
int sub_00000001404757B0(void* pThis, sub_00000001404757B0Unit* pUnit)
{
    if (pUnit)
        pUnit->dwFlags &= ~0xEu;
    sub_000000014026C7B0(pUnit, 1);
    return 1;
}
