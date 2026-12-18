void sub_00000001415E26E0(void* hHandle, unsigned int nValue);   // 0x00000001415E26E0

// 0x00000001415AC680
int sub_00000001415AC680(void* hHandle)
{
    if (hHandle == (void*)-1)
    {
        return 37;
    }

    sub_00000001415E26E0(hHandle, 0xFFFFFFFF);
    return 0;
}
