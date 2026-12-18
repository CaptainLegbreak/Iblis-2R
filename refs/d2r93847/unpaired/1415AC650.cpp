void sub_00000001415E2780(void* hHandle, int nValue, void* pArg);   // 0x00000001415E2780

// 0x00000001415AC650
int sub_00000001415AC650(void* hHandle)
{
    if (hHandle == (void*)-1)
    {
        return 37;
    }

    sub_00000001415E2780(hHandle, 1, nullptr);
    return 0;
}
