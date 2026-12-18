void* sub_000000014115F7A0(void* pArg);   // 0x000000014115F7A0
void sub_00000001411C8980(void* pObject, void* pValue);   // 0x00000001411C8980

// 0x000000014116A0E0
void sub_000000014116A0E0(void* pArg, void** ppValue)
{
    sub_00000001411C8980(sub_000000014115F7A0(pArg), *ppValue);
}
