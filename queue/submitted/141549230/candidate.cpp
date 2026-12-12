extern const char g_00000001415E5B60[];   // 0x00000001415E5B60
void sub_00000001405B4DA0(void* p, unsigned long long nSize);   // 0x00000001405B4DA0

// 0x0000000141549230
void* sub_0000000141549230(const void** pThis, unsigned int nFlags)
{
    *pThis = g_00000001415E5B60;
    if (nFlags & 1)
        sub_00000001405B4DA0(pThis, 0x10);
    return pThis;
}
