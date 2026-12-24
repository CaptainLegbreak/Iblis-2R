#include <new>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        _ReadWriteBarrier();
        const T t = tValue;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T operator=(T t)
    {
        _ReadWriteBarrier();
        tValue = t;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T volatile* operator&() { return &tValue; }
    __forceinline T const volatile* operator&() const { return &tValue; }
};
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

struct Array_1404AF730
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_00000001404AF260(Array_1404AF730* pArray, unsigned long long nCapacity);   // 0x00000001404AF260

// push_back(const T&): the index check keeps a value that lives inside the array valid across the grow.
static inline void Push_1412879C0(Array_1404AF730* pArray, void* const& rValue, void* pValue)
{
    unsigned long long nIndex = (unsigned long long)(((long long)&rValue - (long long)pArray->pData) >> 3);
    if (pArray->nCount == pArray->nCapacity)
        sub_00000001404AF260(pArray, pArray->nCapacity + 1);
    void** pDst = pArray->pData + pArray->nCount;
    if (nIndex < pArray->nCount)
        *pDst = pArray->pData[nIndex];
    else
        *pDst = rValue;
    ++pArray->nCount;
}

struct IFirst_1412879C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

struct ISecond_1412879C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
};

struct Object_1412879C0
{
    char pad000[0xE0];
    ISecond_1412879C0* pSecond;             // 0x0E0
    char pad0E8[0x10];
    IFirst_1412879C0* pFirst;               // 0x0F8
    char pad100[0x48];
    Array_1404AF730 tItems;                 // 0x148
};

// Notifies the two members, then appends the item (when there is one) to the list.
// 0x00000001412879C0
void sub_00000001412879C0(Object_1412879C0* pThis, void* pItem)
{
    if ((*(Atomic<long long>*)&g_0000000141DCE268))
        GetCurrentThreadId();
    pThis->pFirst->Slot3();
    pThis->pSecond->Slot8();
    if (pItem)
        Push_1412879C0(&pThis->tItems, pItem, pItem);
}
