#include <new>
#include <atomic>

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
struct Key_140095180 { const char* data; unsigned long long size; };
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct ICallable_141326320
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
struct Stats_14131FEE0;
void sub_000000014131FEE0(const unsigned long long* pSample, Stats_14131FEE0* pStats, int nMode);   // 0x000000014131FEE0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct PayloadSlot_14111A250;
void sub_000000014111A250(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther);   // 0x000000014111A250
// A function object made from a method bound to its variable.
struct Bound_141326320
{
    union { unsigned long long nValue; const void* pVtbl; unsigned char bOnHeap : 1; };
    void* pOwner;
    char aRest[0x18];
    Bound_141326320(const void* pTable, void* p) { pVtbl = pTable; pOwner = p; }
    ICallable_141326320* Get() { return bOnHeap ? (ICallable_141326320*)(nValue & ~1ull) : (ICallable_141326320*)this; }
    ~Bound_141326320()
    {
        ICallable_141326320* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
extern void* g_00000001417F73C8[];   // 0x00000001417F73C8
extern void* g_00000001417F74B8[];   // 0x00000001417F74B8
extern void* g_00000001417F74E8[];   // 0x00000001417F74E8

struct VarBase_141326320
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0xB0 - 0x08];
    int nFlags;                             // 0xB0
    char _unk0xB4[4];
    Stats_141320320 tStats;                 // 0xB8
    char _unk0xD8[0x120 - 0xD8];
    int nMode;                              // 0x120
    char _unk0x124[4];
    char tPrint[0x28];                      // 0x128
    char tParse[0x28];                      // 0x150
    VarBase_141326320(const Key_140095180& tName, const Key_140095180& tHelp, const String_140035890& tType, const String_140035890& tKind, int nFlags);   // 0x000000014131EE40
};
extern const char g_000000014175599C[];   // 0x000000014175599C
struct Text_141326320 : String_140035890
{
    Text_141326320(const char* p, unsigned long long n) { sub_000000014005CDA0(this, p, p[0] ? n : 0); }
    ~Text_141326320() { if (!(nCapacity & 0x8000000000000000)) { char* pOld = pData; sub_0000000140BB4BD0()->Free(pOld); } }
};

struct Var_141326320 : VarBase_141326320
{
    
    std::atomic<unsigned long long> nValue; std::atomic<unsigned long long> nDefault;
    Var_141326320(const Key_140095180& tName, const Key_140095180& tHelp, unsigned long long n, int nF);
};
// 0x0000000141326320
Var_141326320::Var_141326320(const Key_140095180& tName, const Key_140095180& tHelp, unsigned long long n, int nF)
    : VarBase_141326320(tName, tHelp, Text_141326320(g_000000014175599C, 3), Text_141326320("u64_at", 6), nF)
{
    pVtbl = g_00000001417F73C8; new((void*)&nValue) std::atomic<unsigned long long>(n); new((void*)&nDefault) unsigned long long(n);
    sub_000000014131FEE0((const unsigned long long*)((void*)&nDefault), (Stats_14131FEE0*)&tStats, nMode);
    { Bound_141326320 t(g_00000001417F74B8, this); sub_000000014111A250((PayloadSlot_14111A250*)&t, (PayloadSlot_14111A250*)&tPrint); }
    { Bound_141326320 t(g_00000001417F74E8, this); sub_000000014111A250((PayloadSlot_14111A250*)&t, (PayloadSlot_14111A250*)&tParse); }
}
