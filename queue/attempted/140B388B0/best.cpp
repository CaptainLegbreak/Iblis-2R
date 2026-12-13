extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class Object_140B388B0
{
public:
    virtual void Slot0();
    virtual void DeleteThis();

    long volatile nRefs;            // 0x08
    char pad0C[0x38 - 0x0C];
    char tLock[8];                  // 0x38
};

void** sub_0000000140B2C8B0(void* pList);   // 0x0000000140B2C8B0
void sub_0000000140B38930(Object_140B388B0* pObject, bool bValue);   // 0x0000000140B38930

// Takes the object's lock and a reference, runs 0x140B38930 on it, then drops the lock and the reference.
// 0x0000000140B388B0
void sub_0000000140B388B0(Object_140B388B0* pObject, bool bValue)
{
    void** pLock = sub_0000000140B2C8B0(pObject->tLock);
    if (pObject)
        _InterlockedExchangeAdd(&pObject->nRefs, 1);
    sub_0000000140B38930(pObject, bValue);
    if (pLock)
        *pLock = 0;
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
        pObject->DeleteThis();
}
