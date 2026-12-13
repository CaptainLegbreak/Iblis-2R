void sub_0000000140DB6C40(void* pTarget, int nFirst, int nKind, int nValue);   // 0x0000000140DB6C40

struct Owner_0000000140DAFD60
{
    char aPad[0x174];
    int nLevel;   // 0x174
};

// 0x0000000140DAFD60
int sub_0000000140DAFD60(Owner_0000000140DAFD60* pOwner, void* pTarget)
{
    sub_0000000140DB6C40(pTarget, 0, 0x100, 0x218);
    sub_0000000140DB6C40(pTarget, 0, 0x100, pOwner->nLevel + 1);
    return 0;
}
