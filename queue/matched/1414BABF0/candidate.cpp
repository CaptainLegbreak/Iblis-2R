extern void* g_0000000141557B60[];   // 0x0000000141557B60
void operator delete(void* p, unsigned long long nSize);   // 0x00000001405462D0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x00000001414BABF0
void* sub_00000001414BABF0(const void** pThis, unsigned int nFlags)
{
    *pThis = (const char*)g_0000000141557B60;
    if (nFlags & 1)
        operator delete(pThis, 0x10);
    return pThis;
}
