// iblis: std:c++17
// Wraps a callable in a heap-held forwarding callable and swaps it into the destination slot.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
void sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
unsigned long long* sub_000000014092A4E0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014092A4E0

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern char g_00000001416744F0[];   // 0x0000000141673698

struct IPayload_14092A330
{
    virtual void Destroy(int nFlags);
};

union Function_14092A330
{
    unsigned long long nValue;
    unsigned long long aStorage[5];
};

inline void DestroyFunction_14092A330(Function_14092A330* pFunction)
{
    IPayload_14092A330* pObject = (*(unsigned char*)pFunction & 1) ? (IPayload_14092A330*)(pFunction->nValue & ~1ull) : (IPayload_14092A330*)pFunction;
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005EF70((Tagged14005F1C0*)pFunction);
    }
}

// 0x000000014092A330
Function_14092A330* sub_000000014092A330(Function_14092A330* pThis, Function_14092A330* pOther)
{
    Function_14092A330 tSwap;
    Function_14092A330 tWrapper;
    struct { unsigned long long aWords[5]; } tMoved;
    Function_14092A330* pMoved = (Function_14092A330*)sub_000000014092A4E0(tMoved.aWords, &pOther->nValue);
    tWrapper.nValue = 1;
    void** pWhere = (void**)sub_0000000140B3AC60()->Allocate(0x30, 16);
    if ((void*)pWhere != (void*)&tWrapper)
        tWrapper.nValue = (unsigned long long)pWhere | 1;
    pWhere[0] = g_000000014162B7F8;
    sub_000000014092A4E0((unsigned long long*)&pWhere[1], &pMoved->nValue);
    pWhere[0] = g_00000001416744F0;
    DestroyFunction_14092A330(pMoved);
    tSwap.nValue = 1;
    sub_000000014007FF80(&tSwap.nValue, &tWrapper.nValue);
    DestroyFunction_14092A330(&tWrapper);
    sub_000000014007FF80(&tWrapper.nValue, &pThis->nValue);
    DestroyFunction_14092A330(pThis);
    sub_000000014007FF80(&pThis->nValue, &tSwap.nValue);
    DestroyFunction_14092A330(&tSwap);
    DestroyFunction_14092A330(&tWrapper);
    return pThis;
}
