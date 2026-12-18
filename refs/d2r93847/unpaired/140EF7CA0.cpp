// Destructor body: 0x140EF8250, the member at +0x1070 (0x14107EB00), then the two locks at +0x00 and +0x1038.
// Written from the disassembly as a plain function.

struct D2LogLockStrc;

void sub_0000000140EF8250(void* pObject);   // 0x0000000140EF8250
void sub_000000014107EB00(void* pMember);   // 0x000000014107EB00
void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20

// 0x0000000140EF7CA0
void sub_0000000140EF7CA0(unsigned char* pObject)
{
    sub_0000000140EF8250(pObject);
    sub_000000014107EB00(pObject + 0x1070);
    sub_0000000140078D20_DeleteLock(reinterpret_cast<D2LogLockStrc*>(pObject));
    sub_0000000140078D20_DeleteLock(reinterpret_cast<D2LogLockStrc*>(pObject + 0x1038));
}
