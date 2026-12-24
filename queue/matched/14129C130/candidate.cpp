// Creates a console variable by name, or returns the one that already exists; a second log source under the same name
// is an error.
#include "D2R/Allocator.h"

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_InterlockedExchangeAdd, _ReadWriteBarrier)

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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_14129C130
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void DestroyObject();   // slot 2
    virtual void DestroySelf();     // slot 3
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
};
inline bool TryAddRef(RefCount_14129C130* pRep)
{
    _ReadWriteBarrier();   // an atomic load
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}
// A type-erased callable: bit 0 set means a heap pointer, clear means the object lives here.
struct ICallable_14129C130
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(void* pA, const bool* pB, const char* pC);
};
struct Function_14129C130
{
    union { unsigned long long nValue; unsigned char bOnHeap : 1; };
    char aStorage[0x20];
    ICallable_14129C130* Get()
    {
        return bOnHeap ? (ICallable_14129C130*)(nValue & ~1ull) : (ICallable_14129C130*)this;
    }
    void operator()(void* pA, bool bPlain, char nZero) { Get()->Invoke(pA, &bPlain, &nZero); }
};
struct IParser_14129C130
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const String_1400357E0* pText);
};
struct ParseFunction_14129C130
{
    union { unsigned long long nValue; unsigned char bOnHeap : 1; };
    char aStorage[0x20];
    IParser_14129C130* Get()
    {
        return bOnHeap ? (IParser_14129C130*)(nValue & ~1ull) : (IParser_14129C130*)this;
    }
    void operator()(const String_1400357E0& tText) { const String_1400357E0* p = &tText; Get()->Invoke(p); }
};
struct CVar_14129C130
{
    char _unk0x00[0xB0];
    int nFlags;                             // 0xB0
    char _unk0xB4[0x128 - 0xB4];
    Function_14129C130 tPrint;              // 0x128
    ParseFunction_14129C130 tParse;         // 0x150
    char _unk0x178[8];
};
// A shared pointer; copying one takes a reference only while the object is still alive.
struct Shared_14129C130
{
    CVar_14129C130* pObject;
    RefCount_14129C130* pRep;
    Shared_14129C130() : pObject(0), pRep(0) {}
    Shared_14129C130(CVar_14129C130* p, RefCount_14129C130* r) : pObject(p), pRep(r) {}
    Shared_14129C130(const Shared_14129C130& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep && !TryAddRef(pRep))
            pObject = 0;
    }
    Shared_14129C130(Shared_14129C130&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = 0;
        tOther.pRep = 0;
    }
    __forceinline ~Shared_14129C130()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_14129C130* pCount = pRep;
            pCount->DestroyObject();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRep->DestroySelf();
        }
    }
    void Swap(Shared_14129C130& tOther)
    {
        CVar_14129C130* p = pObject; pObject = tOther.pObject; *(CVar_14129C130* volatile*)&tOther.pObject = p;
        RefCount_14129C130* r = *(RefCount_14129C130* volatile*)&tOther.pRep; tOther.pRep = pRep; pRep = r;
    }
    __forceinline void Assign(const Shared_14129C130& tOther) { Shared_14129C130(tOther).Swap(*this); }
    __forceinline void Assign(Shared_14129C130&& tOther) { Shared_14129C130((Shared_14129C130&&)tOther).Swap(*this); }
};
struct Key_1400845E0 { const char* data; unsigned long long size; };
struct VarNode_14129C130
{
    void* pNext;                            // 0x00
    char aKey[0x28];                        // 0x08
    Shared_14129C130 tVar;                  // 0x30
};
struct DefaultNode_14129C130
{
    void* pNext;                            // 0x00
    char aKey[0x28];                        // 0x08
    String_1400357E0 tText;                 // 0x30
};
struct OverrideNode_14129C130
{
    void* pNext;                            // 0x00
    char aKey[0x28];                        // 0x08
    String_14007A040 tOld;                  // 0x30
    String_1400357E0 tText;                 // 0x58
};
struct Iterator_1400845E0
{
    void* node;
    void** bucket;
    void** end;
    Iterator_1400845E0(void* n, void** b, void** e) : node(n), bucket(b), end(e) {}
};
struct Map_1400845E0
{
    unsigned long long capacity;
    void** buckets;
    unsigned long long count;
    float fMaxLoad;
    Iterator_1400845E0 Find(const Key_1400845E0& key) const;   // 0x00000001400845E0
};
Shared_14129C130* sub_000000014129E690(Map_1400845E0* pMap, const Key_1400845E0* pKey);   // 0x000000014129E690
struct Array_70DF20;
struct SharedPtr_1404D9940;
void sub_000000014069E220(Array_70DF20* p, SharedPtr_1404D9940* source);   // 0x000000014069E220

// A string built from a literal and freed when it goes away.
struct Text_14129EC40 : String_1400357E0
{
    Text_14129EC40(const char* p, unsigned long long n) { sub_000000014005CDB0(this, p, n); }
    ~Text_14129EC40()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Stats_141299D70
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};
struct Stats_14129A2B0;
void sub_000000014129A2B0(const unsigned int* pSample, Stats_14129A2B0* pStats, int nMode);   // 0x000000014129A2B0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct PayloadSlot_141095C00;
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther);   // 0x0000000141095C00
// A function object made from a method bound to its variable.
struct Bound_14129EC40
{
    union { unsigned long long nValue; const void* pVtbl; unsigned char bOnHeap : 1; };
    void* pOwner;
    char aRest[0x18];
    Bound_14129EC40(const void* pTable, void* p) { pVtbl = pTable; pOwner = p; }
    ICallable_14129C130* Get() { return bOnHeap ? (ICallable_14129C130*)(nValue & ~1ull) : (ICallable_14129C130*)this; }
    ~Bound_14129EC40()
    {
        ICallable_14129C130* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
extern void* g_0000000141709BC8[];   // 0x0000000141709BC8
extern void* g_000000014170A1E0[];   // 0x000000014170A1E0
extern void* g_000000014170A820[];   // 0x000000014170A820
extern void* g_000000014170A360[];   // 0x000000014170A360

// What every console variable holds.
struct VarBase_14129EC40
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0xB0 - 0x08];
    int nFlags;                             // 0xB0
    char _unk0xB4[4];
    Stats_141299D70 tStats;                 // 0xB8
    char _unk0xD8[0x120 - 0xD8];
    int nMode;                              // 0x120
    char _unk0x124[4];
    Function_14129C130 tPrint;              // 0x128
    ParseFunction_14129C130 tParse;         // 0x150
    VarBase_14129EC40(const Key_1400845E0& tName, const Key_1400845E0& tHelp, const String_1400357E0& tType, const String_1400357E0& tKind, int nFlags);   // 0x0000000141298890
};
// The variable's flags; a class of its own that is copied into the constructor's argument.
struct Flags_14129EC40
{
    int n;
    Flags_14129EC40(const Flags_14129EC40& tOther) : n(tOther.n) {}
};
// A console variable of one type: its value and its default.
struct Var_14129EC40 : VarBase_14129EC40
{
    unsigned int nValue;
    unsigned int nDefault;
    __forceinline Var_14129EC40(const Key_1400845E0& tName, const Key_1400845E0& tHelp, unsigned int n, Flags_14129EC40 tFlags)
        : VarBase_14129EC40(tName, tHelp, Text_14129EC40("u32", 3), Text_14129EC40("u32", 3), tFlags.n)
    {
        pVtbl = g_000000014170A820;
        nDefault = n;
        nValue = n;
        sub_000000014129A2B0((const unsigned int*)&nDefault, (Stats_14129A2B0*)&tStats, nMode);
        { Bound_14129EC40 t(g_000000014170A1E0, this); sub_0000000141095C00((PayloadSlot_141095C00*)&t, (PayloadSlot_141095C00*)&tPrint); }
        { Bound_14129EC40 t(g_000000014170A360, this); sub_0000000141095C00((PayloadSlot_141095C00*)&t, (PayloadSlot_141095C00*)&tParse); }
    }
};
// The reference counts with the variable behind them.
struct Block_14129C130
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Var_14129EC40 tVar;                     // 0x10
    __forceinline Block_14129C130(const Key_1400845E0& tName, const Key_1400845E0& tHelp, const unsigned int& nValue, const Flags_14129EC40& tFlags)
        : pVtbl(g_0000000141709BC8), nUses(1), nWeaks(1), tVar(tName, tHelp, nValue, tFlags) {}
};
// Builds the variable and its reference counts in the memory given.
// 0x000000014129EC40
static __declspec(noinline) RefCount_14129C130* sub_000000014129EC40(void* pBlock, const Key_1400845E0* pName, const Key_1400845E0* pHelp, const unsigned int* pValue, const int* pFlags)
{
    Block_14129C130* p = (Block_14129C130*)pBlock;
    p->Block_14129C130::Block_14129C130(*pName, *pHelp, *pValue, *(const Flags_14129EC40*)pFlags);
    return (RefCount_14129C130*)p;
}

struct Writer1402DD0C0
{
    const void* pVTable;            // 0x00
    char* _unk0x08;                 // 0x08
    char* _unk0x10;                 // 0x10
    char* _unk0x18;                 // 0x18
    char* pStart;                   // 0x20
    char* pCursor;                  // 0x28
    char* _unk0x30;                 // 0x30
    char* pBuffer;                  // 0x38
    unsigned long long nLength;     // 0x40
    long long nCapacity;            // 0x48
    char aInline[16];               // 0x50
    int nMode;                      // 0x60
};
void sub_00000001402DD0C0(Writer1402DD0C0* pWriter);   // 0x00000001402DD0C0
extern const int g_0000000141645A00[];   // 0x0000000141645A00
extern const char g_0000000141645A68[];   // 0x0000000141645A68
extern const char g_00000001416A5050[];   // 0x00000001416A5050
extern const char g_0000000141645B18[];   // 0x0000000141645B18
struct StreamBase_141480C00
{
    const void* pVTable;            // 0x00
    Writer1402DD0C0* pBuf;          // 0x08
    int nState;                     // 0x10
};
struct StringStream_141480C00
{
    const int* pVbTable;            // 0x00
    Writer1402DD0C0 tWriter;        // 0x08
    StreamBase_141480C00 tBase;     // 0x70
};

struct VarArray_14129C130
{
    char aData[0x18];
    __forceinline void Push(Shared_14129C130&& tVar) { sub_000000014069E220((Array_70DF20*)this, (SharedPtr_1404D9940*)&tVar); }
    __forceinline void PushV(Shared_14129C130 tVar) { sub_000000014069E220((Array_70DF20*)this, (SharedPtr_1404D9940*)&tVar); }
};
struct Registry_14129C130
{
    char _unk0x00[8];
    Map_1400845E0 tDefaults;        // 0x08
    Map_1400845E0 tOverrides;       // 0x28
    bool bChecked;                  // 0x48
    char _unk0x49[0x68 - 0x49];
    VarArray_14129C130 aVars;               // 0x68
    Map_1400845E0 tVars;            // 0x80

    void sub_000000014129C130(const Key_1400845E0& tName, const Key_1400845E0& tHelp, unsigned int nValue, int nFlags, Shared_14129C130& tOut);
};

// 0x000000014129C130
void Registry_14129C130::sub_000000014129C130(const Key_1400845E0& tName, const Key_1400845E0& tHelp, unsigned int nValue, int nFlags, Shared_14129C130& tOut)
{
    {
        VarNode_14129C130* pFound;
        {
            Iterator_1400845E0 itFound = tVars.Find(tName);
            pFound = (VarNode_14129C130*)itFound.node;
        }
        if (pFound)
        {
            if (bChecked && sub_000000014005F000(tName.data, tName.size, "Log.Source.", 0, 11) != 0)
            {
                String_0000000140B47220 tMessage("Duplicate var found: %s", sub_000000014005EDE0((char*)&tName));
                sub_000000014130A780("", "", 0);
            }
            tOut.Assign(pFound->tVar);
            return;
        }
    }

    void* pMemory = GetAllocator()->Allocate(0x190, 0x10);
    Block_14129C130* pBlock = !pMemory ? 0 : (Block_14129C130*)sub_000000014129EC40(pMemory, &tName, &tHelp, &nValue, &nFlags);
    tOut.Assign(Shared_14129C130((CVar_14129C130*)&pBlock->tVar, (RefCount_14129C130*)pBlock));

    Iterator_1400845E0 itDefault = tDefaults.Find(tName);
    if (itDefault.node)
        tOut.pObject->tParse(((DefaultNode_14129C130*)itDefault.node)->tText);

    Iterator_1400845E0 itOverride = tOverrides.Find(tName);
    OverrideNode_14129C130* pOverride = (OverrideNode_14129C130*)itOverride.node;
    if (pOverride)
    {
        StringStream_141480C00 tStream;
        tStream.pVbTable = g_0000000141645A00;
        tStream.tBase.pBuf = &tStream.tWriter;
        tStream.tBase.pVTable = g_00000001416A5050;
        tStream.tBase.nState = 0;
        Writer1402DD0C0* pWriter = &tStream.tWriter;
        pWriter->pVTable = g_0000000141645A68;
        pWriter->_unk0x08 = nullptr;
        pWriter->_unk0x10 = nullptr;
        pWriter->_unk0x18 = nullptr;
        pWriter->pStart = nullptr;
        pWriter->pCursor = nullptr;
        pWriter->_unk0x30 = nullptr;
        pWriter->nLength = 0;
        pWriter->pBuffer = pWriter->aInline;
        pWriter->nCapacity = 0x800000000000000F;
        pWriter->pBuffer[0] = 0;
        pWriter->nMode = 0x10;
        Function_14129C130* pf = &tOut.pObject->tPrint;
        (*pf)(&tStream, true, 0);
        tOut.pObject->tParse(pOverride->tText);
        String_1400357E0 tText;
        unsigned long long nLength = pWriter->pCursor - pWriter->pStart;
        if (nLength > pWriter->nLength)
        {
            pWriter->pBuffer[nLength] = 0;
            pWriter->nLength = nLength;
        }
        sub_000000014005CDB0(&tText, pWriter->pBuffer, pWriter->nLength);
        pOverride->tOld.MoveFrom((String_14007A040&)tText);
        if (!(tText.nCapacity & 0x8000000000000000))
        {
            char* pData = tText.pData;
            sub_0000000140B3AC60()->Free(pData);
        }
        sub_00000001402DD0C0(pWriter);
        *(const void* volatile*)((char*)&tStream + tStream.pVbTable[1]) = g_0000000141645B18;
    }
    tOut.pObject->nFlags = 0;
    sub_000000014129E690(&tVars, &tName)->Assign(tOut);
    VarArray_14129C130* p = &aVars;
    p->Push(Shared_14129C130(tOut));
}
