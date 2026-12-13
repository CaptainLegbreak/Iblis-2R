int sub_00000001403AFED0(void* pItem);   // 0x00000001403AFED0
void sub_0000000140383C10(void* pOwner, void* pItem);   // 0x0000000140383C10
void sub_0000000140383D30(void* pOwner, void* pItem);   // 0x0000000140383D30

// 0x000000014046B260
int sub_000000014046B260(void* pOwner, void* pItem)
{
    if (!sub_00000001403AFED0(pItem))
    {
        sub_0000000140383C10(pOwner, pItem);
        sub_0000000140383D30(pOwner, pItem);
        return 0;
    }
    return 1;
}
