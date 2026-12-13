void sub_00000001410FA470(char* pThis, int nValue);   // 0x00000001410FA470

// 0x00000001410FA460
void sub_00000001410FA460(char* pThis)
{
    sub_00000001410FA470(pThis, *(int*)(*(char**)(pThis + 8) + 0xAC));
}
