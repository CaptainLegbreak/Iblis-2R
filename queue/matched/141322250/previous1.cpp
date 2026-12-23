// Creates a console variable by name, or returns the one that already exists; a second log source under the same name
// is an error.
#include <atomic>
#include "D2R/Allocator.h"

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_InterlockedExchangeAdd, _ReadWriteBarrier)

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

struct RefCount_141322250
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void DestroyObject();   // slot 2
    virtual void DestroySelf();     // slot 3
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
};
inline bool TryAddRef(RefCount_141322250* pRep)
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
struct ICallable_141322250
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(void* pA, const bool* pB, const char* pC);
};
struct Function_141322250
{
    union { unsigned long long nValue; unsigned char bOnHeap : 1; };
    char aStorage[0x20];
    ICallable_141322250* Get()
    {
        return bOnHeap ? (ICallable_141322250*)(nValue & ~1ull) : (ICallable_141322250*)this;
    }
    void operator()(void* pA, bool bPlain, char nZero) { Get()->Invoke(pA, &bPlain, &nZero); }
};
struct IParser_141322250
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const String_140035890* pText);
};
struct ParseFunction_141322250
{
    union { unsigned long long nValue; unsigned char bOnHeap : 1; };
    char aStorage[0x20];
    IParser_141322250* Get()
    {
        return bOnHeap ? (IParser_141322250*)(nValue & ~1ull) : (IParser_141322250*)this;
    }
    void operator()(const String_140035890& tText) { const String_140035890* p = &tText; Get()->Invoke(p); }
};
struct CVar_141322250
{
    char _unk0x00[0xB0];
    int nFlags;                             // 0xB0
    char _unk0xB4[0x128 - 0xB4];
    Function_141322250 tPrint;              // 0x128
    ParseFunction_141322250 tParse;         // 0x150
    char _unk0x178[8];
};
// A shared pointer; copying one takes a reference only while the object is still alive.
struct Shared_141322250
{
    CVar_141322250* pObject;
    RefCount_141322250* pRep;
    Shared_141322250() : pObject(0), pRep(0) {}
    Shared_141322250(CVar_141322250* p, RefCount_141322250* r) : pObject(p), pRep(r) {}
    Shared_141322250(const Shared_141322250& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep && !TryAddRef(pRep))
            pObject = 0;
    }
    Shared_141322250(Shared_141322250&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = 0;
        tOther.pRep = 0;
    }
    __forceinline ~Shared_141322250()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_141322250* pCount = pRep;
            pCount->DestroyObject();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRep->DestroySelf();
        }
    }
    void Swap(Shared_141322250& tOther)
    {
        CVar_141322250* p = pObject; pObject = tOther.pObject; *(CVar_141322250* volatile*)&tOther.pObject = p;
        RefCount_141322250* r = *(RefCount_141322250* volatile*)&tOther.pRep; tOther.pRep = pRep; pRep = r;
    }
    __forceinline void Assign(const Shared_141322250& tOther) { Shared_141322250(tOther).Swap(*this); }
    __forceinline void Assign(Shared_141322250&& tOther) { Shared_141322250((Shared_141322250&&)tOther).Swap(*this); }
};
struct Key_140095180 { const char* data; unsigned long long size; };
struct VarNode_141322250
{
    void* pNext;                            // 0x00
    char aKey[0x28];                        // 0x08
    Shared_141322250 tVar;                  // 0x30
};
struct DefaultNode_141322250
{
    void* pNext;                            // 0x00
    char aKey[0x28];                        // 0x08
    String_140035890 tText;                 // 0x30
};
struct OverrideNode_141322250
{
    void* pNext;                            // 0x00
    char aKey[0x28];                        // 0x08
    String_140088E90 tOld;                  // 0x30
    String_140035890 tText;                 // 0x58
};
struct Iterator_140095180
{
    void* node;
    void** bucket;
    void** end;
    Iterator_140095180(void* n, void** b, void** e) : node(n), bucket(b), end(e) {}
};
struct Map_140095180
{
    unsigned long long capacity;
    void** buckets;
    unsigned long long count;
    float fMaxLoad;
    Iterator_140095180 Find(const Key_140095180& key) const;   // 0x0000000140095180
};
struct Shared_141321910;
Shared_141321910* sub_0000000141324C40(Map_140095180* pMap, const Key_140095180* pKey);   // 0x0000000141324C40
struct Array_70DF20;
struct SharedPtr_140548190;
void sub_000000014070DF20(Array_70DF20* p, SharedPtr_140548190* source);   // 0x000000014070DF20

// A string built from a literal and freed when it goes away.
struct Text_141325010 : String_140035890
{
    Text_141325010(const char* p, unsigned long long n) { sub_000000014005CDA0(this, p, n); }
    ~Text_141325010()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Stats_1413205C0
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};
void sub_00000001413205C0(const unsigned char* pSample, Stats_1413205C0* pStats, int nMode);   // 0x00000001413205C0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct PayloadSlot_14111A250;
void sub_000000014111A250(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther);   // 0x000000014111A250
// A function object made from a method bound to its variable.
struct Bound_141325010
{
    union { unsigned long long nValue; const void* pVtbl; unsigned char bOnHeap : 1; };
    void* pOwner;
    char aRest[0x18];
    Bound_141325010(const void* pTable, void* p) { pVtbl = pTable; pOwner = p; }
    ICallable_141322250* Get() { return bOnHeap ? (ICallable_141322250*)(nValue & ~1ull) : (ICallable_141322250*)this; }
    ~Bound_141325010()
    {
        ICallable_141322250* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
extern void* g_00000001417F7198[];   // 0x00000001417F7198
extern void* g_00000001417F7548[];   // 0x00000001417F7548
extern void* g_00000001417F7AE0[];   // 0x00000001417F7AE0
extern void* g_00000001417F7458[];   // 0x00000001417F7458

// What every console variable holds.
struct VarBase_141325010
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0xB0 - 0x08];
    int nFlags;                             // 0xB0
    char _unk0xB4[4];
    Stats_1413205C0 tStats;                 // 0xB8
    char _unk0xD8[0x120 - 0xD8];
    int nMode;                              // 0x120
    char _unk0x124[4];
    Function_141322250 tPrint;              // 0x128
    ParseFunction_141322250 tParse;         // 0x150
    VarBase_141325010(const Key_140095180& tName, const Key_140095180& tHelp, const String_140035890& tType, const String_140035890& tKind, int nFlags);   // 0x000000014131EE40
};
// The variable's flags; a class of its own that is copied into the constructor's argument.
struct Flags_141325010
{
    int n;
    Flags_141325010(const Flags_141325010& tOther) : n(tOther.n) {}
};
// A console variable of one type: its value and its default.
__forceinline void Put(unsigned char* p, unsigned char n) { *p = n; }
__forceinline void PutA(unsigned char& r, unsigned char n) { __iso_volatile_store8((volatile char*)&r, n); }
struct Var_141325010 : VarBase_141325010
{
    unsigned char nValue;                   // 0x178
    unsigned char nDefault;                 // 0x179
    __forceinline void Rec() { sub_00000001413205C0(&nDefault, &tStats, nMode); }
    __forceinline Var_141325010(const Key_140095180& tName, const Key_140095180& tHelp, unsigned char n, Flags_141325010 tFlags)
        : VarBase_141325010(tName, tHelp, Text_141325010("u8", 2), Text_141325010("u8_at", 5), tFlags.n)
    {
        pVtbl = g_00000001417F7AE0; unsigned char* pnValue = &nValue; *pnValue = n; unsigned char* pnDefault = &nDefault; *pnDefault = n; sub_00000001413205C0(&nDefault, &tStats, nMode);
        { Bound_141325010 t(g_00000001417F7548, this); sub_000000014111A250((PayloadSlot_14111A250*)&t, (PayloadSlot_14111A250*)&tPrint); }
        { Bound_141325010 t(g_00000001417F7458, this); sub_000000014111A250((PayloadSlot_14111A250*)&t, (PayloadSlot_14111A250*)&tParse); }
    }
};
// The reference counts with the variable behind them.
struct Block_141322250
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Var_141325010 tVar;                     // 0x10
    __forceinline Block_141322250(const Key_140095180& tName, const Key_140095180& tHelp, const unsigned char& nValue, const Flags_141325010& tFlags)
        : pVtbl(g_00000001417F7198), nUses(1), nWeaks(1), tVar(tName, tHelp, nValue, tFlags) {}
};
// Builds the variable and its reference counts in the memory given.
// 0x0000000141325010
static __declspec(noinline) RefCount_141322250* sub_0000000141325010(void* pBlock, const Key_140095180* pName, const Key_140095180* pHelp, const unsigned char* pValue, const int* pFlags)
{
    Block_141322250* p = (Block_141322250*)pBlock;
    p->Block_141322250::Block_141322250(*pName, *pHelp, *pValue, *(const Flags_141325010*)pFlags);
    return (RefCount_141322250*)p;
}

struct Writer1403265B0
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
void sub_00000001403265B0(Writer1403265B0* pWriter);   // 0x00000001403265B0
extern const int g_0000000141732028[];   // 0x0000000141732028
extern const char g_0000000141732118[];   // 0x0000000141732118
extern const char g_0000000141792910[];   // 0x0000000141792910
extern const char g_0000000141732110[];   // 0x0000000141732110
struct StreamBase_14150F240
{
    const void* pVTable;            // 0x00
    Writer1403265B0* pBuf;          // 0x08
    int nState;                     // 0x10
};
struct StringStream_14150F240
{
    const int* pVbTable;            // 0x00
    Writer1403265B0 tWriter;        // 0x08
    StreamBase_14150F240 tBase;     // 0x70
};

struct VarArray_141322250
{
    char aData[0x18];
    __forceinline void Push(Shared_141322250&& tVar) { sub_000000014070DF20((Array_70DF20*)this, (SharedPtr_140548190*)&tVar); }
    __forceinline void PushV(Shared_141322250 tVar) { sub_000000014070DF20((Array_70DF20*)this, (SharedPtr_140548190*)&tVar); }
};
struct Registry_141322250
{
    char _unk0x00[8];
    Map_140095180 tDefaults;        // 0x08
    Map_140095180 tOverrides;       // 0x28
    bool bChecked;                  // 0x48
    char _unk0x49[0x68 - 0x49];
    VarArray_141322250 aVars;               // 0x68
    Map_140095180 tVars;            // 0x80

    void sub_0000000141322250(const Key_140095180& tName, const Key_140095180& tHelp, unsigned char nValue, int nFlags, Shared_141322250& tOut);
};

// 0x0000000141322250
void Registry_141322250::sub_0000000141322250(const Key_140095180& tName, const Key_140095180& tHelp, unsigned char nValue, int nFlags, Shared_141322250& tOut)
{
    {
        VarNode_141322250* pFound;
        {
            Iterator_140095180 itFound = tVars.Find(tName);
            pFound = (VarNode_141322250*)itFound.node;
        }
        if (pFound)
        {
            if (bChecked && sub_000000014005F220(tName.data, tName.size, "Log.Source.", 0, 11) != 0)
            {
                String_0000000140BC1560 tMessage("Duplicate var found: %s", sub_000000014005EF30((char*)&tName));
                sub_00000001413995E0(g_00000001415F6C40, g_00000001415F6C40, 0);
            }
            tOut.Assign(pFound->tVar);
            return;
        }
    }

    void* pMemory = GetAllocator()->Allocate(0x190, 0x10);
    Block_141322250* pBlock = !pMemory ? 0 : (Block_141322250*)sub_0000000141325010(pMemory, &tName, &tHelp, &nValue, &nFlags);
    tOut.Assign(Shared_141322250((CVar_141322250*)&pBlock->tVar, (RefCount_141322250*)pBlock));

    Iterator_140095180 itDefault = tDefaults.Find(tName);
    if (itDefault.node)
        tOut.pObject->tParse(((DefaultNode_141322250*)itDefault.node)->tText);

    Iterator_140095180 itOverride = tOverrides.Find(tName);
    OverrideNode_141322250* pOverride = (OverrideNode_141322250*)itOverride.node;
    if (pOverride)
    {
        StringStream_14150F240 tStream;
        tStream.pVbTable = g_0000000141732028;
        tStream.tBase.pBuf = &tStream.tWriter;
        tStream.tBase.pVTable = g_0000000141792910;
        tStream.tBase.nState = 0;
        Writer1403265B0* pWriter = &tStream.tWriter;
        pWriter->pVTable = g_0000000141732118;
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
        Function_141322250* pf = &tOut.pObject->tPrint;
        (*pf)(&tStream, true, 0);
        tOut.pObject->tParse(pOverride->tText);
        String_140035890 tText;
        unsigned long long nLength = pWriter->pCursor - pWriter->pStart;
        if (nLength > pWriter->nLength)
        {
            pWriter->pBuffer[nLength] = 0;
            pWriter->nLength = nLength;
        }
        sub_000000014005CDA0(&tText, pWriter->pBuffer, pWriter->nLength);
        pOverride->tOld.MoveFrom((String_140088E90&)tText);
        if (!(tText.nCapacity & 0x8000000000000000))
        {
            char* pData = tText.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
        sub_00000001403265B0(pWriter);
        *(const void* volatile*)((char*)&tStream + tStream.pVbTable[1]) = g_0000000141732110;
    }
    tOut.pObject->nFlags = 0;
    ((Shared_141322250*)sub_0000000141324C40(&tVars, &tName))->Assign(tOut);
    VarArray_141322250* p = &aVars;
    p->Push(Shared_141322250(tOut));
}
