// Passes the global at 0x141CFBE88 and the referenced pointer to sub_0000000140AFB7B0.
extern void* g_0000000141CFBE88;   // 0x0000000141CFBE88

void sub_0000000140AFB7B0(void* pOwner, void* pValue);   // 0x0000000140AFB7B0

// 0x0000000140AAFA10
void sub_0000000140AAFA10(void* pUnused, void* const* ppValue)
{
    return sub_0000000140AFB7B0(g_0000000141CFBE88, *ppValue);
}
