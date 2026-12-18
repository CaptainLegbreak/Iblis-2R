struct D2LogLockStrc;

void sub_0000000141173750(void* pObject);   // 0x0000000141173750
void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
void sub_00000001411732A0(void* pMember);   // 0x00000001411732A0

// 0x00000001411733F0
void sub_00000001411733F0(char* pObject)
{
    sub_0000000141173750(pObject);
    sub_0000000140078D20_DeleteLock((D2LogLockStrc*)(pObject + 8));
    sub_00000001411732A0(pObject + 0x18);
}
