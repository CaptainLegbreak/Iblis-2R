// Forwards the second argument to sub_00000001402C8FD0 with a zero second argument.
void sub_00000001402C8FD0(void* pValue, unsigned char nType);   // 0x00000001402C8FD0

// 0x00000001402C9070
void sub_00000001402C9070(void* pUnused, void* pValue)
{
    return sub_00000001402C8FD0(pValue, 0);
}
