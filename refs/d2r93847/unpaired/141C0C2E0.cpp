// True when 0x141BC6C70 returns 0 for the second argument and 1.

int sub_0000000141BC6C70(void* pObject, int nValue);   // 0x0000000141BC6C70

// 0x0000000141C0C2E0
bool sub_0000000141C0C2E0(void* pContext, void* pObject)
{
    return sub_0000000141BC6C70(pObject, 1) == 0;
}
