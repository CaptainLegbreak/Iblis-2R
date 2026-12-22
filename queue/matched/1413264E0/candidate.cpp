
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
struct ICallable_1413264E0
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
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct PayloadSlot_14111A250;
void sub_000000014111A250(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther);   // 0x000000014111A250
// A function object made from a method bound to its variable.
struct Bound_1413264E0
{
    union { unsigned long long nValue; const void* pVtbl; unsigned char bOnHeap : 1; };
    void* pOwner;
    char aRest[0x18];
    Bound_1413264E0(const void* pTable, void* p) { pVtbl = pTable; pOwner = p; }
    ICallable_1413264E0* Get() { return bOnHeap ? (ICallable_1413264E0*)(nValue & ~1ull) : (ICallable_1413264E0*)this; }
    ~Bound_1413264E0()
    {
        ICallable_1413264E0* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
extern void* g_00000001417F7410[];   // 0x00000001417F7410
extern void* g_00000001417F7398[];   // 0x00000001417F7398
extern void* g_00000001417F72D8[];   // 0x00000001417F72D8

struct VarBase_1413264E0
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
    VarBase_1413264E0(const Key_140095180& tName, const Key_140095180& tHelp, const String_140035890& tType, const String_140035890& tKind, int nFlags);   // 0x000000014131EE40
};
struct Text_1413264E0 : String_140035890
{
    Text_1413264E0(const char* p, unsigned long long n) { sub_000000014005CDA0(this, p, p[0] ? n : 0); }
    Text_1413264E0(const Text_1413264E0& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~Text_1413264E0() { if (!(nCapacity & 0x8000000000000000)) { char* pOld = pData; sub_0000000140BB4BD0()->Free(pOld); } }
};

struct Var_1413264E0 : VarBase_1413264E0
{
    Text_1413264E0 tValue, tDefault;
    Var_1413264E0(const Key_140095180& tName, const Key_140095180& tHelp, Text_1413264E0 tText, int nF);
    const Text_1413264E0& SetTable(const Text_1413264E0& t) { pVtbl = g_00000001417F7410; return t; }
};
// 0x00000001413264E0
Var_1413264E0::Var_1413264E0(const Key_140095180& tName, const Key_140095180& tHelp, Text_1413264E0 tText, int nF)
    : VarBase_1413264E0(tName, tHelp, Text_1413264E0("Str", 3), Text_1413264E0("Str", 3), nF)
    , tValue(SetTable(tText)), tDefault(tText)
{
    { Bound_1413264E0 t(g_00000001417F7398, this); sub_000000014111A250((PayloadSlot_14111A250*)&t, (PayloadSlot_14111A250*)&tPrint); }
    { Bound_1413264E0 t(g_00000001417F72D8, this); sub_000000014111A250((PayloadSlot_14111A250*)&t, (PayloadSlot_14111A250*)&tParse); }
}
