// Constructor: initialises the lock (+0x00) and the two condition variables (+0x08, +0x10) and clears the count at
// +0x18. Written from the disassembly as a plain function.

struct D2LogLockStrc;

struct sub_0000000141227270_Object
{
    unsigned char aLock[0x8];                        // +0x00
    unsigned char aCondition08[0x8];                 // +0x08
    unsigned char aCondition10[0x8];                 // +0x10
    int nCount;                                      // +0x18
};

bool sub_000000014122AD70_InitLock(D2LogLockStrc* pLock);   // 0x000000014122AD70
bool sub_000000014122C980(void* pConditionVariable);   // 0x000000014122C980

// 0x0000000141227270
sub_0000000141227270_Object* sub_0000000141227270(sub_0000000141227270_Object* pObject)
{
    sub_000000014122AD70_InitLock(reinterpret_cast<D2LogLockStrc*>(pObject));
    sub_000000014122C980(pObject->aCondition08);
    sub_000000014122C980(pObject->aCondition10);
    pObject->nCount = 0;
    return pObject;
}
