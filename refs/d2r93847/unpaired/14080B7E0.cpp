struct sub_000000014080B7E0_Self
{
    char _unk0x00[0x50];
    void* pChild;                                    // +0x50
};

void sub_000000014081BC70(sub_000000014080B7E0_Self* pSelf);   // 0x000000014081BC70
void sub_00000001408208C0(void* pChild);   // 0x00000001408208C0

// 0x000000014080B7E0
void sub_000000014080B7E0(sub_000000014080B7E0_Self* pSelf)
{
    sub_000000014081BC70(pSelf);
    if (pSelf->pChild)
    {
        sub_00000001408208C0(pSelf->pChild);
    }
}
