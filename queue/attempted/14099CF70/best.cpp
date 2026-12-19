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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
unsigned long long* sub_000000014099D120(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014099D120

extern void* g_0000000141717548[];   // 0x0000000141717548
extern char g_0000000141761718[];   // 0x0000000141760880

struct IPayload_14099CF70
{
    virtual void Destroy(int nFlags);
};

union Function_14099CF70
{
    unsigned long long nValue;
    unsigned long long aStorage[5];
};

inline void DestroyFunction_14099CF70(Function_14099CF70* pFunction)
{
    IPayload_14099CF70* pObject = (*(unsigned char*)pFunction & 1) ? (IPayload_14099CF70*)(pFunction->nValue & ~1ull) : (IPayload_14099CF70*)pFunction;
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005F1C0((Tagged14005F1C0*)pFunction);
    }
}

// 0x000000014099CF70
Function_14099CF70* sub_000000014099CF70(Function_14099CF70* pThis, Function_14099CF70* pOther)
{
    Function_14099CF70 tSwap;
    Function_14099CF70 tWrapper;
    struct { unsigned long long aWords[5]; } tMoved;
    Function_14099CF70* pMoved = (Function_14099CF70*)sub_000000014099D120(tMoved.aWords, &pOther->nValue);
    tWrapper.nValue = 1;
    void** pWhere = (void**)sub_0000000140BB4BD0()->Allocate(0x30, 16);
    if ((void*)pWhere != (void*)&tWrapper)
        tWrapper.nValue = (unsigned long long)pWhere | 1;
    pWhere[0] = g_0000000141717548;
    sub_000000014099D120((unsigned long long*)&pWhere[1], &pMoved->nValue);
    pWhere[0] = g_0000000141761718;
    DestroyFunction_14099CF70(pMoved);
    tSwap.nValue = 1;
    sub_000000014008F8C0(&tSwap.nValue, &tWrapper.nValue);
    DestroyFunction_14099CF70(&tWrapper);
    sub_000000014008F8C0(&tWrapper.nValue, &pThis->nValue);
    DestroyFunction_14099CF70(pThis);
    sub_000000014008F8C0(&pThis->nValue, &tSwap.nValue);
    DestroyFunction_14099CF70(&tSwap);
    DestroyFunction_14099CF70(&tWrapper);
    return pThis;
}
