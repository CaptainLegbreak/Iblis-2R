struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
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

struct Stats_141320FD0
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};
void sub_0000000141320FD0(const double* pSample, Stats_141320FD0* pStats, int nMode);   // 0x0000000141320FD0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct PayloadSlot_14111A250;
void sub_000000014111A250(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther);   // 0x000000014111A250
extern const char g_00000001417F7B50[];   // 0x00000001417F7B50
extern void* g_00000001417F7198[];   // 0x00000001417F7198
extern void* g_00000001417F7668[];   // 0x00000001417F7668
extern void* g_00000001417F78B8[];   // 0x00000001417F78B8
extern void* g_00000001417F7608[];   // 0x00000001417F7608

struct ICallable_1413255B0
{
    virtual void Destroy(int nFlags);
};
// A function object made from a method bound to its variable.  Bit 0 set means a heap pointer, clear means the object lives here.
struct Bound_1413255B0
{
    union { unsigned long long nValue; const void* pVtbl; unsigned char bOnHeap : 1; };
    void* pOwner;
    char aRest[0x18];
    Bound_1413255B0(const void* pTable, void* p) { pVtbl = pTable; pOwner = p; }
    ICallable_1413255B0* Get() { return bOnHeap ? (ICallable_1413255B0*)(nValue & ~1ull) : (ICallable_1413255B0*)this; }
    ~Bound_1413255B0()
    {
        ICallable_1413255B0* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
struct Function_1413255B0 { unsigned long long nValue; char aStorage[0x20]; };
struct Key_1413255B0 { const char* data; unsigned long long size; };

struct VarBase_1413255B0
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0xB8 - 0x08];
    Stats_141320FD0 tStats;                 // 0xB8
    char _unk0xD8[0x120 - 0xD8];
    int nMode;                              // 0x120
    char _unk0x124[4];
    Function_1413255B0 tPrint;              // 0x128
    Function_1413255B0 tParse;              // 0x150
    VarBase_1413255B0(const Key_1413255B0& tName, const Key_1413255B0& tHelp, const String_140035890& tType, const String_140035890& tKind, int nFlags);   // 0x000000014131EE40
};
struct Text_1413255B0 : String_140035890
{
    Text_1413255B0(const char* p, unsigned long long n) { sub_000000014005CDA0(this, p, n); }
    ~Text_1413255B0() { if (!(nCapacity & 0x8000000000000000)) { char* pOld = pData; sub_0000000140BB4BD0()->Free(pOld); } }
};

// The variable's flags, and its value where that has a class of its own: both are copied into the constructor's arguments.
struct Flags_1413255B0
{
    int n;
    Flags_1413255B0(const Flags_1413255B0& tOther) : n(tOther.n) {}
};

// A console variable: its value and its default.
struct Var_1413255B0 : VarBase_1413255B0
{
    double nValue;                          // 0x178
    double nDefault;
    __forceinline Var_1413255B0(const Key_1413255B0& tName, const Key_1413255B0& tHelp, double n, Flags_1413255B0 tFlags)
        : VarBase_1413255B0(tName, tHelp, Text_1413255B0(g_00000001417F7B50, 3), Text_1413255B0(g_00000001417F7B50, 3), tFlags.n)
    {
        nDefault = n;
        pVtbl = g_00000001417F7668;
        nValue = n;
        sub_0000000141320FD0(&nDefault, &tStats, nMode);
        { Bound_1413255B0 t(g_00000001417F78B8, this); sub_000000014111A250((PayloadSlot_14111A250*)&t, (PayloadSlot_14111A250*)&tPrint); }
        { Bound_1413255B0 t(g_00000001417F7608, this); sub_000000014111A250((PayloadSlot_14111A250*)&t, (PayloadSlot_14111A250*)&tParse); }
    }
};
// The reference counts with the variable behind them, as a shared pointer allocates them together.
struct Block_1413255B0
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Var_1413255B0 tVar;                     // 0x10

    Block_1413255B0(const Key_1413255B0& tName, const Key_1413255B0& tHelp, const double& n, const Flags_1413255B0& nFlags);
};

// 0x00000001413255B0
Block_1413255B0::Block_1413255B0(const Key_1413255B0& tName, const Key_1413255B0& tHelp, const double& n, const Flags_1413255B0& nFlags)
    : pVtbl(g_00000001417F7198), nUses(1), nWeaks(1), tVar(tName, tHelp, n, nFlags)
{
}
