extern "C" void _mm_pause(void);
extern "C" void* _InterlockedExchangePointer(void* volatile* pTarget, void* pValue);
#pragma intrinsic(_InterlockedExchangePointer)
#pragma intrinsic(_mm_pause)

void* sub_0000000140B43680(void* pTable, long long nKind, long long nId);   // 0x0000000140B43680
// iblis: differs this caller forwards both arguments as full 64-bit registers (mov r8, rdx / mov rdx, r9), so they are declared 64-bit here

struct sub_00000001407510C0_Object
{
    char aUnk00[0x20];
    void* pTable;            // 0x20
    void* volatile pLock;    // 0x28
};

// 0x00000001407510C0
void* sub_00000001407510C0(sub_00000001407510C0_Object* pObject, long long nId, long long nKind)
{
    void* volatile* ppLock = &pObject->pLock;
    while (_InterlockedExchangePointer(ppLock, (void*)ppLock))
    {
        do
            _mm_pause();
        while (*ppLock);
    }
    void* pResult = sub_0000000140B43680(pObject->pTable, nKind, nId);
    *ppLock = nullptr;
    return pResult;
}
