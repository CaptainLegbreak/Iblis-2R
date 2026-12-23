extern const char g_00000001415E5B60[];   // 0x00000001415E5B60
void operator delete(void* p, unsigned long long nSize);   // 0x00000001405B4DA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000141549230
void* sub_0000000141549230(const void** pThis, unsigned int nFlags)
{
    *pThis = g_00000001415E5B60;
    if (nFlags & 1)
        operator delete(pThis, 0x10);
    return pThis;
}
