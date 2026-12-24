// iblis: std:c++17
#include <intrin.h>
#include <vcruntime_new.h>
#include <string.h>

using U64 = unsigned long long;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0 { U64 nValue; unsigned char bHeap : 1; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
U64* sub_00000001407659D0(U64* pTo, const U64* pFrom);   // 0x00000001407659D0

struct Callable_99CA90;
struct Object_99CA90;
struct Array_99CE20;
struct Value_99CE20
{
    int nKind;
    U64 nValue;
};

struct ICallback_140869280
{
    virtual void Destroy(unsigned int nFlags);
};

struct Payload_1412F4B00
{
    U64 nTag;
    U64 aData[4];

    Payload_1412F4B00() : nTag(1) {}
    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0

    void Clear()
    {
        ICallback_140869280* p = nTag & 1
            ? reinterpret_cast<ICallback_140869280*>(nTag & ~1ull)
            : reinterpret_cast<ICallback_140869280*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Options_140803430
{
    U64 n0;
    void* _unk0x08[11];
    bool b60;
    bool b61;
    unsigned char nMode;
    unsigned char _unk0x63;
    unsigned int _unk0x64;
    void* _unk0x68[18];
};
Options_140803430* sub_0000000140803430(Options_140803430* p);   // 0x0000000140803430

struct Control_140869280
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dispose();
    virtual void Destroy();
    volatile long nStrong;
    volatile long nWeak;

    bool Acquire()
    {
        long n = nStrong;
        while (n)
        {
            long prior = _InterlockedCompareExchange(&nStrong, n + 1, n);
            if (prior == n)
                return true;
            n = prior;
        }
        return false;
    }
};

struct Shared_140869280
{
    void* pValue;
    Control_140869280* pControl;
};

struct Source_140869280
{
    char _unk0x00[0x10];
    U64 nHandle;
    char _unk0x18[0x54];
    unsigned char nType;
    char _unk0x6D[0x43];
};
struct Context_140869280
{
    char _unk0x00[0x260];
    char aResource[0x980];
    U64 nKey;
};

struct String_140869280
{
    char* pData;
    U64 nSize;
    U64 nCapacity : 63;
    U64 bFixed : 1;
    char aBuffer[16];
};
String_140869280* sub_0000000140B4AF00(String_140869280* pString, unsigned int nIndex);   // 0x0000000140B4AF00
void sub_000000014005EE20(String_140869280* pString, U64 nOffset, const char* pName, U64 nSize);   // 0x000000014005EE20

struct Record_14084E5D0
{
    Source_140869280* pSource;
    void* pTarget;
    unsigned int nState;
    U64 aValues[4];
    Payload_1412F4B00 tFirst;
    Payload_1412F4B00 tSecond;

    Record_14084E5D0(Source_140869280* p, void* pDest)
        : pSource(p), pTarget(pDest), nState(0)
    {
        for (int j = 0; j < 4; ++j)
            aValues[j] = 0;
        for (int j = 0; j < 4; ++j)
            tFirst.aData[j] = 0;
        tFirst.nTag = 1;
        for (int j = 0; j < 4; ++j)
            tSecond.aData[j] = 0;
        tSecond.nTag = 1;
    }
};

struct Vector_14086BB40
{
    Record_14084E5D0* pData;
    U64 nSize;
    U64 nCapacity : 63;
    U64 bFixed : 1;

    void Reserve(U64 nCount);   // 0x000000014086BB40

    Record_14084E5D0* Append(Source_140869280* p, void* pDest)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        auto* pRecord = new (pData + nSize) Record_14084E5D0(p, pDest);
        ++nSize;
        return pRecord;
    }
};

struct Output_140869280 : Vector_14086BB40
{
    alignas(8) char aStorage[6 * sizeof(Record_14084E5D0)];
    Payload_1412F4B00 tFirst;
    Payload_1412F4B00 tSecond;

    void Init()
    {
        pData = reinterpret_cast<Record_14084E5D0*>(aStorage);
        nSize = 0;
        nCapacity = 6;
        bFixed = 1;
        for (int j = 0; j < 4; ++j)
            tFirst.aData[j] = 0;
        tFirst.nTag = 1;
        for (int j = 0; j < 4; ++j)
            tSecond.aData[j] = 0;
        tSecond.nTag = 1;
        Payload_1412F4B00 tB;
        Payload_1412F4B00 tA;
        sub_00000001407659D0(&tFirst.nTag, &tA.nTag);
        sub_00000001407659D0(&tSecond.nTag, &tB.nTag);
        tA.Clear();
        tB.Clear();
    }
};

struct Device_140869280;
struct VTable_140869280
{
    void* aSlots[29];
    void (*Get)(Device_140869280*, U64*, void*, U64*);
    void* aMore[2];
    void (*Set)(Device_140869280*, U64, int, int, int, U64*);
};
struct Device_140869280 { VTable_140869280* pVtbl; };

struct Binding_140869280
{
    char aFirst[0x20];
    char aValues[0x18];
    char aSecond[0x18];
};
Binding_140869280* sub_0000000140929B20(Record_14084E5D0* pRecord, Options_140803430* pOptions, Shared_140869280* pOwner);   // 0x0000000140929B20
void sub_000000014092A1E0(Array_99CE20* p, const Value_99CE20* source);   // 0x000000014092A1E0
void sub_000000014092A330(void* pList, Payload_1412F4B00* pCallable);   // 0x000000014092A330
Object_99CA90* sub_0000000140929E50(Object_99CA90* p, Callable_99CA90* source);   // 0x0000000140929E50
extern const unsigned int g_0000000141590210[];   // 0x0000000141590210
extern void* g_000000014166E310[];   // 0x000000014166E310
extern void* g_000000014166E340[];   // 0x000000014166E340

struct Capture_140869280
{
    Source_140869280* pSource;
    unsigned int nIndex;
    unsigned int nNext;
    bool bFlag;
};

struct Selection_140869280
{
    Source_140869280* pSource;
    unsigned int nIndex;
};

// Build the pair of bindings in inline storage. Each binding uses the previous
// source handle and captures the indices for its update callbacks.
// 0x0000000140869280
Output_140869280* sub_0000000140869280(Output_140869280* pOut, Device_140869280* pDevice,
    Context_140869280* pContext, Shared_140869280* pOwner, Source_140869280* pSource,
    void* pUnused, char* pTargets, const char* szName)
{
    Options_140803430 tOptions;
    sub_0000000140803430(&tOptions);
    tOptions.n0 = pContext->nKey;
    tOptions.b60 = true;
    tOptions.b61 = true;
    tOptions.nMode = 7;
    pOut->Init();

    pTargets += 0x18;
    for (unsigned int nNext = 1; nNext < 3; ++nNext, pTargets += 0x18)
    {
        const unsigned int nIndex = nNext - 1;
        const bool bFlag = (g_0000000141590210[pSource->nType] >> 5) & 1;
        String_140869280 tName;
        auto* pString = sub_0000000140B4AF00(&tName, nIndex);
        sub_000000014005EE20(pString, 0, szName, *szName ? strlen(szName) : 0);
        auto* pRecord = pOut->Append(pSource + nNext, pTargets);
        Shared_140869280 tCopy = {pOwner->pValue, pOwner->pControl};
        if (tCopy.pControl && !tCopy.pControl->Acquire())
            tCopy.pValue = nullptr;
        auto* pBinding = sub_0000000140929B20(pRecord, &tOptions, &tCopy);

        U64 nSource = pSource[nIndex].nHandle;
        U64 nHandle;
        U64 nInfo;
        pDevice->pVtbl->Get(pDevice, &nInfo, pContext->aResource, &nHandle);
        Value_99CE20 tValue = {10, nHandle};
        sub_000000014092A1E0(reinterpret_cast<Array_99CE20*>(pBinding->aValues), &tValue);
        pDevice->pVtbl->Set(pDevice, nHandle, 0, 0, 1, &nSource);

        Payload_1412F4B00 tUpdate;
        tUpdate.nTag = reinterpret_cast<U64>(g_000000014166E310);
        Capture_140869280 tCapture = {pSource, nIndex, nNext, bFlag};
        memcpy(tUpdate.aData, &tCapture, sizeof(tCapture));
        Payload_1412F4B00 tClone(tUpdate);
        sub_000000014092A330(pBinding->aSecond, &tClone);
        tClone.Clear();

        Payload_1412F4B00 tSelect;
        tSelect.nTag = reinterpret_cast<U64>(g_000000014166E340);
        Selection_140869280 tSelection = {pSource, nIndex};
        memcpy(tSelect.aData, &tSelection, sizeof(tSelection));
        sub_0000000140929E50(reinterpret_cast<Object_99CA90*>(pBinding), reinterpret_cast<Callable_99CA90*>(&tSelect));
        tSelect.Clear();
        tUpdate.Clear();

        if (!tName.bFixed)
        {
            void* pData = tName.pData;
            sub_0000000140B3AC60()->Free(pData);
        }
    }

    Control_140869280* p = pOwner->pControl;
    if (p && _InterlockedExchangeAdd(&p->nStrong, -1) == 1)
    {
        p->Dispose();
        if (_InterlockedExchangeAdd(&p->nWeak, -1) == 1)
            p->Destroy();
    }
    return pOut;
}
