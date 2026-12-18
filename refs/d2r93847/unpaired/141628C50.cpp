// True when 0x14163FFC0 succeeds (a non-negative result) for the object behind the first argument.

int sub_000000014163FFC0(void* pObject, void* pArg2, void* pArg1);   // 0x000000014163FFC0

// 0x0000000141628C50
bool sub_0000000141628C50(void** ppObject, void* pArg1, void* pArg2)
{
    return sub_000000014163FFC0(*ppObject, pArg2, pArg1) >= 0;
}
