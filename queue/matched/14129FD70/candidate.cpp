#include <new>
#include <atomic>

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
struct Key_1400845E0 { const char* data; unsigned long long size; };
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct ICallable_14129FD70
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
struct Stats_141299930;
void sub_0000000141299930(const unsigned long long* pSample, Stats_141299930* pStats, int nMode);   // 0x0000000141299930
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct PayloadSlot_141095C00;
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther);   // 0x0000000141095C00
// A function object made from a method bound to its variable.
struct Bound_14129FD70
{
    union { unsigned long long nValue; const void* pVtbl; unsigned char bOnHeap : 1; };
    void* pOwner;
    char aRest[0x18];
    Bound_14129FD70(const void* pTable, void* p) { pVtbl = pTable; pOwner = p; }
    ICallable_14129FD70* Get() { return bOnHeap ? (ICallable_14129FD70*)(nValue & ~1ull) : (ICallable_14129FD70*)this; }
    ~Bound_14129FD70()
    {
        ICallable_14129FD70* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
extern void* g_000000014170A120[];   // 0x000000014170A120
extern void* g_000000014170A240[];   // 0x000000014170A240
extern void* g_000000014170A2A0[];   // 0x000000014170A2A0

struct VarBase_14129FD70
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0xB0 - 0x08];
    int nFlags;                             // 0xB0
    char _unk0xB4[4];
    Stats_141299D70 tStats;                 // 0xB8
    char _unk0xD8[0x120 - 0xD8];
    int nMode;                              // 0x120
    char _unk0x124[4];
    char tPrint[0x28];                      // 0x128
    char tParse[0x28];                      // 0x150
    VarBase_14129FD70(const Key_1400845E0& tName, const Key_1400845E0& tHelp, const String_1400357E0& tType, const String_1400357E0& tKind, int nFlags);   // 0x0000000141298890
};
extern const char g_00000001416688A0[];   // 0x00000001416688A0
struct Text_14129FD70 : String_1400357E0
{
    Text_14129FD70(const char* p, unsigned long long n) { sub_000000014005CDB0(this, p, p[0] ? n : 0); }
    ~Text_14129FD70() { if (!(nCapacity & 0x8000000000000000)) { char* pOld = pData; sub_0000000140B3AC60()->Free(pOld); } }
};

struct Var_14129FD70 : VarBase_14129FD70
{
    
    std::atomic<unsigned long long> nValue; std::atomic<unsigned long long> nDefault;
    Var_14129FD70(const Key_1400845E0& tName, const Key_1400845E0& tHelp, unsigned long long n, int nF);
};
// 0x000000014129FD70
Var_14129FD70::Var_14129FD70(const Key_1400845E0& tName, const Key_1400845E0& tHelp, unsigned long long n, int nF)
    : VarBase_14129FD70(tName, tHelp, Text_14129FD70(g_00000001416688A0, 3), Text_14129FD70("u64_at", 6), nF)
{
    pVtbl = g_000000014170A120; new((void*)&nValue) std::atomic<unsigned long long>(n); new((void*)&nDefault) unsigned long long(n);
    sub_0000000141299930((const unsigned long long*)((void*)&nDefault), (Stats_141299930*)&tStats, nMode);
    { Bound_14129FD70 t(g_000000014170A240, this); sub_0000000141095C00((PayloadSlot_141095C00*)&t, (PayloadSlot_141095C00*)&tPrint); }
    { Bound_14129FD70 t(g_000000014170A2A0, this); sub_0000000141095C00((PayloadSlot_141095C00*)&t, (PayloadSlot_141095C00*)&tParse); }
}
