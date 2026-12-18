// Calls 0x141A73370 with sub_0000000140078D20_DeleteLock as its deleter.

struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
void* sub_0000000141A73370(void* pArg1, void* pArg2, void* pArg3, void (*pfDelete)(D2LogLockStrc* pLock), void* pArg5);   // 0x0000000141A73370

// 0x0000000141A73350
void* sub_0000000141A73350(void* pArg1, void* pArg2, void* pArg3)
{
    return sub_0000000141A73370(pArg1, pArg2, pArg3, sub_0000000140078D20_DeleteLock, nullptr);
}
