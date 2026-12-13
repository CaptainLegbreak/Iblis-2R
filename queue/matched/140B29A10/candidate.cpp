// Passes the global at 0x141DEB0B8 and the referenced pointer to sub_0000000140B75720.
extern void* g_0000000141DEB0B8;   // 0x0000000141DEB0B8

void sub_0000000140B75720(void* pOwner, void* pValue);   // 0x0000000140B75720

// 0x0000000140B29A10
void sub_0000000140B29A10(void* pUnused, void* const* ppValue)
{
    return sub_0000000140B75720(g_0000000141DEB0B8, *ppValue);
}
