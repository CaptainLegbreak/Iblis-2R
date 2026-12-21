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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0 { U64 nValue; unsigned char bHeap : 1; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
U64* sub_00000001407D6AF0(U64* pTo, const U64* pFrom);   // 0x00000001407D6AF0

struct Callable_99CA90;
struct Object_99CA90;
struct Array_99CE20;
struct Value_99CE20
{
    int nKind;
    U64 nValue;
};

struct ICallback_1408DA780
{
    virtual void Destroy(unsigned int nFlags);
};

struct Payload_1413832F0
{
    U64 nTag;
    U64 aData[4];

    Payload_1413832F0() : nTag(1) {}
    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0

    void Clear()
    {
        ICallback_1408DA780* p = nTag & 1
            ? reinterpret_cast<ICallback_1408DA780*>(nTag & ~1ull)
            : reinterpret_cast<ICallback_1408DA780*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Options_140874670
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
Options_140874670* sub_0000000140874670(Options_140874670* p);   // 0x0000000140874670

struct Control_1408DA780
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

struct Shared_1408DA780
{
    void* pValue;
    Control_1408DA780* pControl;
};

struct Source_1408DA780
{
    char _unk0x00[0x10];
    U64 nHandle;
    char _unk0x18[0x54];
    unsigned char nType;
    char _unk0x6D[0x43];
};
struct Context_1408DA780
{
    char _unk0x00[0x260];
    char aResource[0x980];
    U64 nKey;
};

struct String_1408DA780
{
    char* pData;
    U64 nSize;
    U64 nCapacity : 63;
    U64 bFixed : 1;
    char aBuffer[16];
};
String_1408DA780* sub_0000000140BC5240(String_1408DA780* pString, unsigned int nIndex);   // 0x0000000140BC5240
void sub_000000014005F070(String_1408DA780* pString, U64 nOffset, const char* pName, U64 nSize);   // 0x000000014005F070

struct Record_1408BFAD0
{
    Source_1408DA780* pSource;
    void* pTarget;
    unsigned int nState;
    U64 aValues[4];
    Payload_1413832F0 tFirst;
    Payload_1413832F0 tSecond;

    Record_1408BFAD0(Source_1408DA780* p, void* pDest)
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

struct Vector_1408DD040
{
    Record_1408BFAD0* pData;
    U64 nSize;
    U64 nCapacity : 63;
    U64 bFixed : 1;

    void Reserve(U64 nCount);   // 0x00000001408DD040

    Record_1408BFAD0* Append(Source_1408DA780* p, void* pDest)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        auto* pRecord = new (pData + nSize) Record_1408BFAD0(p, pDest);
        ++nSize;
        return pRecord;
    }
};

struct Output_1408DA780 : Vector_1408DD040
{
    alignas(8) char aStorage[6 * sizeof(Record_1408BFAD0)];
    Payload_1413832F0 tFirst;
    Payload_1413832F0 tSecond;

    void Init()
    {
        pData = reinterpret_cast<Record_1408BFAD0*>(aStorage);
        nSize = 0;
        nCapacity = 6;
        bFixed = 1;
        for (int j = 0; j < 4; ++j)
            tFirst.aData[j] = 0;
        tFirst.nTag = 1;
        for (int j = 0; j < 4; ++j)
            tSecond.aData[j] = 0;
        tSecond.nTag = 1;
        Payload_1413832F0 tB;
        Payload_1413832F0 tA;
        sub_00000001407D6AF0(&tFirst.nTag, &tA.nTag);
        sub_00000001407D6AF0(&tSecond.nTag, &tB.nTag);
        tA.Clear();
        tB.Clear();
    }
};

struct Device_1408DA780;
struct VTable_1408DA780
{
    void* aSlots[29];
    void (*Get)(Device_1408DA780*, U64*, void*, U64*);
    void* aMore[2];
    void (*Set)(Device_1408DA780*, U64, int, int, int, U64*);
};
struct Device_1408DA780 { VTable_1408DA780* pVtbl; };

struct Binding_1408DA780
{
    char aFirst[0x20];
    char aValues[0x18];
    char aSecond[0x18];
};
Binding_1408DA780* sub_000000014099C760(Record_1408BFAD0* pRecord, Options_140874670* pOptions, Shared_1408DA780* pOwner);   // 0x000000014099C760
void sub_000000014099CE20(Array_99CE20* p, const Value_99CE20* source);   // 0x000000014099CE20
void sub_000000014099CF70(void* pList, Payload_1413832F0* pCallable);   // 0x000000014099CF70
Object_99CA90* sub_000000014099CA90(Object_99CA90* p, Callable_99CA90* source);   // 0x000000014099CA90
extern const unsigned int g_0000000141671F90[];   // 0x0000000141671F90
extern void* g_000000014175B500[];   // 0x000000014175B500
extern void* g_000000014175B530[];   // 0x000000014175B530

struct Capture_1408DA780
{
    Source_1408DA780* pSource;
    unsigned int nIndex;
    unsigned int nNext;
    bool bFlag;
};

struct Selection_1408DA780
{
    Source_1408DA780* pSource;
    unsigned int nIndex;
};

// Build the pair of bindings in inline storage. Each binding uses the previous
// source handle and captures the indices for its update callbacks.
// 0x00000001408DA780
Output_1408DA780* sub_00000001408DA780(Output_1408DA780* pOut, Device_1408DA780* pDevice,
    Context_1408DA780* pContext, Shared_1408DA780* pOwner, Source_1408DA780* pSource,
    void* pUnused, char* pTargets, const char* szName)
{
    Options_140874670 tOptions;
    sub_0000000140874670(&tOptions);
    tOptions.n0 = pContext->nKey;
    tOptions.b60 = true;
    tOptions.b61 = true;
    tOptions.nMode = 7;
    pOut->Init();

    pTargets += 0x18;
    for (unsigned int nNext = 1; nNext < 3; ++nNext, pTargets += 0x18)
    {
        const unsigned int nIndex = nNext - 1;
        const bool bFlag = (g_0000000141671F90[pSource->nType] >> 5) & 1;
        String_1408DA780 tName;
        auto* pString = sub_0000000140BC5240(&tName, nIndex);
        sub_000000014005F070(pString, 0, szName, *szName ? strlen(szName) : 0);
        auto* pRecord = pOut->Append(pSource + nNext, pTargets);
        Shared_1408DA780 tCopy = {pOwner->pValue, pOwner->pControl};
        if (tCopy.pControl && !tCopy.pControl->Acquire())
            tCopy.pValue = nullptr;
        auto* pBinding = sub_000000014099C760(pRecord, &tOptions, &tCopy);

        U64 nSource = pSource[nIndex].nHandle;
        U64 nHandle;
        U64 nInfo;
        pDevice->pVtbl->Get(pDevice, &nInfo, pContext->aResource, &nHandle);
        Value_99CE20 tValue = {10, nHandle};
        sub_000000014099CE20(reinterpret_cast<Array_99CE20*>(pBinding->aValues), &tValue);
        pDevice->pVtbl->Set(pDevice, nHandle, 0, 0, 1, &nSource);

        Payload_1413832F0 tUpdate;
        tUpdate.nTag = reinterpret_cast<U64>(g_000000014175B500);
        Capture_1408DA780 tCapture = {pSource, nIndex, nNext, bFlag};
        memcpy(tUpdate.aData, &tCapture, sizeof(tCapture));
        Payload_1413832F0 tClone(tUpdate);
        sub_000000014099CF70(pBinding->aSecond, &tClone);
        tClone.Clear();

        Payload_1413832F0 tSelect;
        tSelect.nTag = reinterpret_cast<U64>(g_000000014175B530);
        Selection_1408DA780 tSelection = {pSource, nIndex};
        memcpy(tSelect.aData, &tSelection, sizeof(tSelection));
        sub_000000014099CA90(reinterpret_cast<Object_99CA90*>(pBinding), reinterpret_cast<Callable_99CA90*>(&tSelect));
        tSelect.Clear();
        tUpdate.Clear();

        if (!tName.bFixed)
        {
            void* pData = tName.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }

    Control_1408DA780* p = pOwner->pControl;
    if (p && _InterlockedExchangeAdd(&p->nStrong, -1) == 1)
    {
        p->Dispose();
        if (_InterlockedExchangeAdd(&p->nWeak, -1) == 1)
            p->Destroy();
    }
    return pOut;
}
