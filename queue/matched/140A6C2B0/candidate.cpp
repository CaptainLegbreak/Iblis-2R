struct Owner_AE6040
{
    char pad0[0x1C8];
    void* p1C8;
};

void sub_0000000140A6C410(Owner_AE6040* pOwner, void* a, void* b, int nCount, void* pContext, int* pResult);   // 0x0000000140A6C410

// 0x0000000140A6C2B0
bool sub_0000000140A6C2B0(Owner_AE6040* pOwner, void* a, void* b, int nCount)
{
    int nResult = 0;
    if (nCount)
        sub_0000000140A6C410(pOwner, a, b, nCount, pOwner->p1C8, &nResult);
    return nResult <= 0;
}
