// Creates a console variable of one type. While a registry exists the newest one makes it; before that the variable is
// built here and its registration is kept for later.
#include "D2R/Allocator.h"

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct RefCount_14131FBD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void DestroyObject();   // slot 2
    virtual void DestroySelf();     // slot 3
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
};
struct CVar_14131FBD0
{
    char _unk0x00[0x180];
};
// A shared pointer; copying one takes a reference only while the object is still alive.
struct Shared_14131FBD0
{
    CVar_14131FBD0* pObject;        // 0x00
    RefCount_14131FBD0* pRep;       // 0x08

    Shared_14131FBD0(CVar_14131FBD0* pNew, RefCount_14131FBD0* pNewRep) : pObject(pNew), pRep(pNewRep) {}
    Shared_14131FBD0(const Shared_14131FBD0& tOther)
     {
        RefCount_14131FBD0* pCount = tOther.pRep; pObject = tOther.pObject; pRep = pCount; if (pCount)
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
    Shared_14131FBD0(Shared_14131FBD0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline ~Shared_14131FBD0()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_14131FBD0* pCount = pRep;
            pCount->DestroyObject();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRep->DestroySelf();
        }
    }
    void Swap(Shared_14131FBD0& tOther)
    {
        CVar_14131FBD0* pOld = pObject;
        pObject = tOther.pObject;
        *(CVar_14131FBD0* volatile*)&tOther.pObject = pOld;
        RefCount_14131FBD0* pOldRep = *(RefCount_14131FBD0* volatile*)&tOther.pRep;
        tOther.pRep = pRep;
        pRep = pOldRep;
    }
    __forceinline void Assign(const Shared_14131FBD0& tOther) { Shared_14131FBD0(tOther).Swap(*this); }
};
struct Key_140095180
{
    const char* data;               // 0x00
    unsigned long long size;        // 0x08
};
// A callable kept in place or on the heap; bit 0 set means a heap pointer.
struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    sub_0000000140069E80_Object* Get()
    {
        return bHeap ? (sub_0000000140069E80_Object*)(nValue & ~1ull) : (sub_0000000140069E80_Object*)this;
    }
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
struct String_140088E90
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct String_0000000140BC1560
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
    String_0000000140BC1560(const char* szFormat, ...);   // 0x0000000140BC1560
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
long long sub_000000014005EF30(char* pThis);   // 0x000000014005EF30
unsigned long long sub_000000014005F220(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize);   // 0x000000014005F220
[[noreturn]] void sub_00000001413995E0(const char* szExpression, const char* szFile, int nLine);   // 0x00000001413995E0
// iblis: differs its matched body ignores the three arguments every caller passes
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct ICallable_14131FBD0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(void* pA, const bool* pB, const char* pC);
};
struct Function_14131FBD0
{
    union { unsigned long long nValue; unsigned char bOnHeap : 1; };
    char aStorage[0x20];
    ICallable_14131FBD0* Get()
    {
        return bOnHeap ? (ICallable_14131FBD0*)(nValue & ~1ull) : (ICallable_14131FBD0*)this;
    }
    void operator()(void* pA, bool bPlain, char nZero) { Get()->Invoke(pA, &bPlain, &nZero); }
};
struct IParser_14131FBD0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const String_140035890* pText);
};
struct ParseFunction_14131FBD0
{
    union { unsigned long long nValue; unsigned char bOnHeap : 1; };
    char aStorage[0x20];
    IParser_14131FBD0* Get()
    {
        return bOnHeap ? (IParser_14131FBD0*)(nValue & ~1ull) : (IParser_14131FBD0*)this;
    }
    void operator()(const String_140035890& tText) { const String_140035890* p = &tText; Get()->Invoke(p); }
};
extern void* g_00000001417F7198[];   // 0x00000001417F7198
struct ICallable_141326150
{
    virtual void Destroy(int nFlags);
};
struct Stats_141320320
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};
struct sub_000000014131F500_List;
struct Stats_14131FEE0;
void sub_000000014131FEE0(const unsigned long long* pSample, Stats_14131FEE0* pStats, int nMode);   // 0x000000014131FEE0
struct PayloadSlot_14111A250;
void sub_000000014111A250(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther);   // 0x000000014111A250
// A function object made from a method bound to its variable.
struct Bound_141326150
{
    union { unsigned long long nValue; const void* pVtbl; unsigned char bOnHeap : 1; };
    void* pOwner;
    char aRest[0x18];
    Bound_141326150(const void* pTable, void* p) { pVtbl = pTable; pOwner = p; }
    ICallable_141326150* Get() { return bOnHeap ? (ICallable_141326150*)(nValue & ~1ull) : (ICallable_141326150*)this; }
    ~Bound_141326150()
    {
        ICallable_141326150* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
extern void* g_00000001417F73C8[];   // 0x00000001417F73C8
extern void* g_00000001417F76E0[];   // 0x00000001417F76E0
extern void* g_00000001417F79C0[];   // 0x00000001417F79C0

struct VarBase_141326150
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0xB0 - 0x08];
    int nFlags;                             // 0xB0
    char _unk0xB4[4];
    Stats_141320320 tStats;                 // 0xB8
    char _unk0xD8[0x120 - 0xD8];
    int nMode;                              // 0x120
    char _unk0x124[4];
    Function_14131FBD0 tPrint;                 // 0x128
    ParseFunction_14131FBD0 tParse;                 // 0x150
    VarBase_141326150(const Key_140095180& tName, const Key_140095180& tHelp, const String_140035890& tType, const String_140035890& tKind, int nFlags);   // 0x000000014131EE40
};
extern const char g_000000014175599C[];   // 0x000000014175599C
struct Text_141326150 : String_140035890
{
    Text_141326150(const char* p, unsigned long long n) { sub_000000014005CDA0(this, p, p[0] ? n : 0); }
    ~Text_141326150() { if (!(nCapacity & 0x8000000000000000)) { char* pOld = pData; sub_0000000140BB4BD0()->Free(pOld); } }
};

// A console variable that holds a 64-bit number: its value and its default.
namespace {
struct Var_141326150 : VarBase_141326150
{
    unsigned long long nValue, nDefault;
    __declspec(noinline) Var_141326150(const Key_140095180& tName, const Key_140095180& tHelp, unsigned long long n, int nF);
};
// 0x0000000141326150
Var_141326150::Var_141326150(const Key_140095180& tName, const Key_140095180& tHelp, unsigned long long n, int nF)
    : VarBase_141326150(tName, tHelp, Text_141326150(g_000000014175599C, 3), Text_141326150(g_000000014175599C, 3), nF)
{
    pVtbl = g_00000001417F73C8;
    nDefault = n; nValue = n;
    sub_000000014131FEE0((const unsigned long long*)&nDefault, (Stats_14131FEE0*)&tStats, nMode);
    { Bound_141326150 t(g_00000001417F76E0, this); sub_000000014111A250((PayloadSlot_14111A250*)&t, (PayloadSlot_14111A250*)&tPrint); }
    { Bound_141326150 t(g_00000001417F79C0, this); sub_000000014111A250((PayloadSlot_14111A250*)&t, (PayloadSlot_14111A250*)&tParse); }
}
}
// The reference counts with the variable behind them.
struct Block_14131FBD0
{
    const void* pVtbl;              // 0x00
    long nUses;                     // 0x08
    long nWeaks;                    // 0x0C
    Var_141326150 tVar;       // 0x10
};
struct Registry_141321910
{
    void sub_0000000141321910(const Key_140095180& tName, const Key_140095180& tHelp, unsigned long long nValue, int nFlags, Shared_14131FBD0& tOut);   // 0x0000000141321910
};

extern void* g_00000001417F77F8[];   // 0x00000001417F77F8

// The variable's registration, run once a registry exists.
struct Pending_14131FBD0
{
    Tagged14005F1C0 tSlot;          // 0x00
    Shared_14131FBD0 tVar;          // 0x08
    Shared_14131FBD0* pOut;         // 0x18

    __forceinline Pending_14131FBD0(Shared_14131FBD0&& tFrom, Shared_14131FBD0* pTo) : tVar(static_cast<Shared_14131FBD0&&>(tFrom)), pOut(pTo)
    {
        tSlot.nValue = (unsigned long long)g_00000001417F77F8;
    }
};
struct Entry_140069B10
{
    char aData[0x28];

    __forceinline Entry_140069B10(const Shared_14131FBD0& tVar, Shared_14131FBD0& tOut)
    {
        Pending_14131FBD0* pPending = (Pending_14131FBD0*)aData;
        pPending->Pending_14131FBD0::Pending_14131FBD0(Shared_14131FBD0(tVar), &tOut);
    }
    __forceinline ~Entry_140069B10()
    {
        if (sub_0000000140069E80_Object* pHeld = ((Tagged14005F1C0*)aData)->Get())
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
struct Vector_140069B10
{
    Entry_140069B10* pData;         // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10

    void PushBack(const Entry_140069B10& tValue);   // 0x0000000140069B10
};
// The value, a class of its own.
struct Value_14131FBD0
{
    unsigned long long n;
    explicit Value_14131FBD0(unsigned long long nNew) : n(nNew) {}
};
struct Registries_14131FBD0
{
    Vector_140069B10 aPending;      // 0x00
    Registry_141321910*** pMap;      // 0x18
    unsigned long long nMapSize;    // 0x20
    unsigned long long nOffset;     // 0x28
    unsigned long long nCount;      // 0x30

    bool Empty() const { return nCount == 0; }
    Registry_141321910*& Back()
    {
        const unsigned long long nLast = *(const volatile unsigned long long*)&nCount - 1;
        return pMap[((nLast + nOffset) >> 3) & (nMapSize - 1)][(nLast + nOffset) & 7];
    }
    void sub_000000014131FBD0(const Key_140095180& tName, const Key_140095180& tHelp, unsigned long long nValue, int nFlags, Shared_14131FBD0& tOut);
};

// 0x000000014131FBD0
void Registries_14131FBD0::sub_000000014131FBD0(const Key_140095180& tName, const Key_140095180& tHelp, unsigned long long nValue, int nFlags, Shared_14131FBD0& tOut)
{
    Value_14131FBD0 tValue(nValue);
    if (!Empty())
    {
        Back()->sub_0000000141321910(tName, tHelp, tValue.n, nFlags, tOut);
        return;
    }
    void* pMemory = GetAllocator()->Allocate(0x198, 0x10);
    Block_14131FBD0* pBlock = (Block_14131FBD0*)pMemory;
    if (!pMemory)
        pBlock = nullptr;
    else
    {
        pBlock->nUses = 1;
        pBlock->nWeaks = 1;
        pBlock->pVtbl = g_00000001417F7198;
        new (&pBlock->tVar) Var_141326150(tName, tHelp, nValue, nFlags);
    }
    Shared_14131FBD0 tNew((CVar_14131FBD0*)&pBlock->tVar, (RefCount_14131FBD0*)pBlock);
    tOut.Assign(tNew);
    aPending.PushBack(Entry_140069B10(tNew, tOut));
}
