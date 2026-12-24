// Creates a console variable of one type. While a registry exists the newest one makes it; before that the variable is
// built here and its registration is kept for later.
#include "D2R/Allocator.h"

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct RefCount_141299620
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void DestroyObject();   // slot 2
    virtual void DestroySelf();     // slot 3
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
};
struct CVar_141299620
{
    char _unk0x00[0x180];
};
// A shared pointer; copying one takes a reference only while the object is still alive.
struct Shared_141299620
{
    CVar_141299620* pObject;        // 0x00
    RefCount_141299620* pRep;       // 0x08

    Shared_141299620(CVar_141299620* pNew, RefCount_141299620* pNewRep) : pObject(pNew), pRep(pNewRep) {}
    Shared_141299620(const Shared_141299620& tOther)
     {
        RefCount_141299620* pCount = tOther.pRep; pObject = tOther.pObject; pRep = pCount; if (pCount)
        {
            _ReadWriteBarrier(); long nUses = pCount->nUses;
            for (;;)
            {
                if (nUses == 0)
                {
                    pObject = nullptr;
                    break;
                }
                const long nOld = _InterlockedCompareExchange(&pCount->nUses, nUses + 1, nUses);
                if (nOld == nUses)
                    break;
                nUses = nOld;
            }
        }
    }
    Shared_141299620(Shared_141299620&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline ~Shared_141299620()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_141299620* pCount = pRep;
            pCount->DestroyObject();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRep->DestroySelf();
        }
    }
    void Swap(Shared_141299620& tOther)
    {
        CVar_141299620* pOld = pObject;
        pObject = tOther.pObject;
        *(CVar_141299620* volatile*)&tOther.pObject = pOld;
        RefCount_141299620* pOldRep = *(RefCount_141299620* volatile*)&tOther.pRep;
        tOther.pRep = pRep;
        pRep = pOldRep;
    }
    __forceinline void Assign(const Shared_141299620& tOther) { Shared_141299620(tOther).Swap(*this); }
};
struct Key_1400845E0
{
    const char* data;               // 0x00
    unsigned long long size;        // 0x08
};
// A callable kept in place or on the heap; bit 0 set means a heap pointer.
struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    sub_0000000140064930_Object* Get()
    {
        return bHeap ? (sub_0000000140064930_Object*)(nValue & ~1ull) : (sub_0000000140064930_Object*)this;
    }
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
struct String_14007A040
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct String_0000000140B47220
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
    String_0000000140B47220(const char* szFormat, ...);   // 0x0000000140B47220
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
long long sub_000000014005EDE0(char* pThis);   // 0x000000014005EDE0
unsigned long long sub_000000014005F000(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize);   // 0x000000014005F000
[[noreturn]] void sub_000000014130A780(const char* szExpression, const char* szFile, int nLine);   // 0x000000014130A780
// iblis: differs its matched body ignores the three arguments every caller passes
extern const char g_0000000141568C30[];   // 0x0000000141568C30

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct ICallable_141299620
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(void* pA, const bool* pB, const char* pC);
};
struct Function_141299620
{
    union { unsigned long long nValue; unsigned char bOnHeap : 1; };
    char aStorage[0x20];
    ICallable_141299620* Get()
    {
        return bOnHeap ? (ICallable_141299620*)(nValue & ~1ull) : (ICallable_141299620*)this;
    }
    void operator()(void* pA, bool bPlain, char nZero) { Get()->Invoke(pA, &bPlain, &nZero); }
};
struct IParser_141299620
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const String_1400357E0* pText);
};
struct ParseFunction_141299620
{
    union { unsigned long long nValue; unsigned char bOnHeap : 1; };
    char aStorage[0x20];
    IParser_141299620* Get()
    {
        return bOnHeap ? (IParser_141299620*)(nValue & ~1ull) : (IParser_141299620*)this;
    }
    void operator()(const String_1400357E0& tText) { const String_1400357E0* p = &tText; Get()->Invoke(p); }
};
extern void* g_0000000141709BC8[];   // 0x0000000141709BC8
struct ICallable_14129FBA0
{
    virtual void Destroy(int nFlags);
};
struct Stats_141299D70
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};
struct sub_0000000141298F50_List;
struct Stats_141299930;
void sub_0000000141299930(const unsigned long long* pSample, Stats_141299930* pStats, int nMode);   // 0x0000000141299930
struct PayloadSlot_141095C00;
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther);   // 0x0000000141095C00
// A function object made from a method bound to its variable.
struct Bound_14129FBA0
{
    union { unsigned long long nValue; const void* pVtbl; unsigned char bOnHeap : 1; };
    void* pOwner;
    char aRest[0x18];
    Bound_14129FBA0(const void* pTable, void* p) { pVtbl = pTable; pOwner = p; }
    ICallable_14129FBA0* Get() { return bOnHeap ? (ICallable_14129FBA0*)(nValue & ~1ull) : (ICallable_14129FBA0*)this; }
    ~Bound_14129FBA0()
    {
        ICallable_14129FBA0* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
extern void* g_000000014170A120[];   // 0x000000014170A120
extern void* g_000000014170A468[];   // 0x000000014170A468
extern void* g_000000014170A748[];   // 0x000000014170A748

struct VarBase_14129FBA0
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0xB0 - 0x08];
    int nFlags;                             // 0xB0
    char _unk0xB4[4];
    Stats_141299D70 tStats;                 // 0xB8
    char _unk0xD8[0x120 - 0xD8];
    int nMode;                              // 0x120
    char _unk0x124[4];
    Function_141299620 tPrint;                 // 0x128
    ParseFunction_141299620 tParse;                 // 0x150
    VarBase_14129FBA0(const Key_1400845E0& tName, const Key_1400845E0& tHelp, const String_1400357E0& tType, const String_1400357E0& tKind, int nFlags);   // 0x0000000141298890
};
extern const char g_00000001416688A0[];   // 0x00000001416688A0
struct Text_14129FBA0 : String_1400357E0
{
    Text_14129FBA0(const char* p, unsigned long long n) { sub_000000014005CDB0(this, p, p[0] ? n : 0); }
    ~Text_14129FBA0() { if (!(nCapacity & 0x8000000000000000)) { char* pOld = pData; sub_0000000140B3AC60()->Free(pOld); } }
};

// A console variable that holds a 64-bit number: its value and its default.
namespace {
struct Var_14129FBA0 : VarBase_14129FBA0
{
    unsigned long long nValue, nDefault;
    __declspec(noinline) Var_14129FBA0(const Key_1400845E0& tName, const Key_1400845E0& tHelp, unsigned long long n, int nF);
};
// 0x000000014129FBA0
Var_14129FBA0::Var_14129FBA0(const Key_1400845E0& tName, const Key_1400845E0& tHelp, unsigned long long n, int nF)
    : VarBase_14129FBA0(tName, tHelp, Text_14129FBA0(g_00000001416688A0, 3), Text_14129FBA0(g_00000001416688A0, 3), nF)
{
    pVtbl = g_000000014170A120;
    nDefault = n; nValue = n;
    sub_0000000141299930((const unsigned long long*)&nDefault, (Stats_141299930*)&tStats, nMode);
    { Bound_14129FBA0 t(g_000000014170A468, this); sub_0000000141095C00((PayloadSlot_141095C00*)&t, (PayloadSlot_141095C00*)&tPrint); }
    { Bound_14129FBA0 t(g_000000014170A748, this); sub_0000000141095C00((PayloadSlot_141095C00*)&t, (PayloadSlot_141095C00*)&tParse); }
}
}
// The reference counts with the variable behind them.
struct Block_141299620
{
    const void* pVtbl;              // 0x00
    long nUses;                     // 0x08
    long nWeaks;                    // 0x0C
    Var_14129FBA0 tVar;       // 0x10
};
struct Registry_14129B360
{
    void sub_000000014129B360(const Key_1400845E0& tName, const Key_1400845E0& tHelp, unsigned long long nValue, int nFlags, Shared_141299620& tOut);   // 0x000000014129B360
};

extern void* g_000000014170A138[];   // 0x000000014170A138

// The variable's registration, run once a registry exists.
struct Pending_141299620
{
    Tagged14005F1C0 tSlot;          // 0x00
    Shared_141299620 tVar;          // 0x08
    Shared_141299620* pOut;         // 0x18

    __forceinline Pending_141299620(Shared_141299620&& tFrom, Shared_141299620* pTo) : tVar(static_cast<Shared_141299620&&>(tFrom)), pOut(pTo)
    {
        tSlot.nValue = (unsigned long long)g_000000014170A138;
    }
};
struct Entry_1400645C0
{
    char aData[0x28];

    __forceinline Entry_1400645C0(const Shared_141299620& tVar, Shared_141299620& tOut)
    {
        Pending_141299620* pPending = (Pending_141299620*)aData;
        pPending->Pending_141299620::Pending_141299620(Shared_141299620(tVar), &tOut);
    }
    __forceinline ~Entry_1400645C0()
    {
        if (sub_0000000140064930_Object* pHeld = ((Tagged14005F1C0*)aData)->Get())
        {
            pHeld->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct Vector_1400645C0
{
    Entry_1400645C0* pData;         // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10

    void PushBack(const Entry_1400645C0& tValue);   // 0x00000001400645C0
};
// The value, a class of its own.
struct Value_141299620
{
    unsigned long long n;
    explicit Value_141299620(unsigned long long nNew) : n(nNew) {}
};
struct Registries_141299620
{
    Vector_1400645C0 aPending;      // 0x00
    Registry_14129B360*** pMap;      // 0x18
    unsigned long long nMapSize;    // 0x20
    unsigned long long nOffset;     // 0x28
    unsigned long long nCount;      // 0x30

    bool Empty() const { return nCount == 0; }
    Registry_14129B360*& Back()
    {
        const unsigned long long nLast = *(const volatile unsigned long long*)&nCount - 1;
        return pMap[((nLast + nOffset) >> 3) & (nMapSize - 1)][(nLast + nOffset) & 7];
    }
    void sub_0000000141299620(const Key_1400845E0& tName, const Key_1400845E0& tHelp, unsigned long long nValue, int nFlags, Shared_141299620& tOut);
};

// 0x0000000141299620
void Registries_141299620::sub_0000000141299620(const Key_1400845E0& tName, const Key_1400845E0& tHelp, unsigned long long nValue, int nFlags, Shared_141299620& tOut)
{
    Value_141299620 tValue(nValue);
    if (!Empty())
    {
        Back()->sub_000000014129B360(tName, tHelp, tValue.n, nFlags, tOut);
        return;
    }
    void* pMemory = GetAllocator()->Allocate(0x198, 0x10);
    Block_141299620* pBlock = (Block_141299620*)pMemory;
    if (!pMemory)
        pBlock = nullptr;
    else
    {
        pBlock->nUses = 1;
        pBlock->nWeaks = 1;
        pBlock->pVtbl = g_0000000141709BC8;
        new (&pBlock->tVar) Var_14129FBA0(tName, tHelp, nValue, nFlags);
    }
    Shared_141299620 tNew((CVar_141299620*)&pBlock->tVar, (RefCount_141299620*)pBlock);
    tOut.Assign(tNew);
    aPending.PushBack(Entry_1400645C0(tNew, tOut));
}
