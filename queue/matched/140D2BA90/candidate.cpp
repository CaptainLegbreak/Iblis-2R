void sub_0000000140D32970(void* pTarget, int nFirst, int nKind, int nValue);   // 0x0000000140D32970

struct Owner_0000000140D2BA90
{
    char aPad[0x174];
    int nLevel;   // 0x174
};

// 0x0000000140D2BA90
int sub_0000000140D2BA90(Owner_0000000140D2BA90* pOwner, void* pTarget)
{
    sub_0000000140D32970(pTarget, 0, 0x100, 0x218);
    sub_0000000140D32970(pTarget, 0, 0x100, pOwner->nLevel + 1);
    return 0;
}
