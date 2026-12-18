struct D2LogLockStrc;

void sub_00000001413C0190(void* pMember);   // 0x00000001413C0190
void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20

// 0x000000014139BDB0
void sub_000000014139BDB0(char* pSystem)
{
    sub_00000001413C0190(pSystem + 0x50D088);
    sub_0000000140078D20_DeleteLock((D2LogLockStrc*)(pSystem + 0x50D230));
}
