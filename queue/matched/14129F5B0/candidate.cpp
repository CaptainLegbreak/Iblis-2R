struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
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

struct Stats_14129A780
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};
void sub_000000014129A780(const int* pValue, Stats_14129A780* pStats, int nMode);   // 0x000000014129A780
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct PayloadSlot_141095C00;
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther);   // 0x0000000141095C00
extern void* g_0000000141709BC8[];   // 0x0000000141709BC8
extern void* g_000000014170A528[];   // 0x000000014170A528
extern void* g_000000014170A168[];   // 0x000000014170A168
extern void* g_000000014170A2D0[];   // 0x000000014170A2D0

struct ICallable_14129F5B0
{
    virtual void Destroy(int nFlags);
};
// A function object made from a method bound to its variable.  Bit 0 set means a heap pointer, clear means the object lives here.
struct Bound_14129F5B0
{
    union { unsigned long long nValue; const void* pVtbl; unsigned char bOnHeap : 1; };
    void* pOwner;
    char aRest[0x18];
    Bound_14129F5B0(const void* pTable, void* p) { pVtbl = pTable; pOwner = p; }
    ICallable_14129F5B0* Get() { return bOnHeap ? (ICallable_14129F5B0*)(nValue & ~1ull) : (ICallable_14129F5B0*)this; }
    ~Bound_14129F5B0()
    {
        ICallable_14129F5B0* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct Function_14129F5B0 { unsigned long long nValue; char aStorage[0x20]; };
struct Key_14129F5B0 { const char* data; unsigned long long size; };

struct VarBase_14129F5B0
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0xB8 - 0x08];
    Stats_14129A780 tStats;                 // 0xB8
    char _unk0xD8[0x120 - 0xD8];
    int nMode;                              // 0x120
    char _unk0x124[4];
    Function_14129F5B0 tPrint;              // 0x128
    Function_14129F5B0 tParse;              // 0x150
    VarBase_14129F5B0(const Key_14129F5B0& tName, const Key_14129F5B0& tHelp, const String_1400357E0& tType, const String_1400357E0& tKind, int nFlags);   // 0x0000000141298890
};
struct Text_14129F5B0 : String_1400357E0
{
    Text_14129F5B0(const char* p, unsigned long long n) { sub_000000014005CDB0(this, p, n); }
    ~Text_14129F5B0() { if (!(nCapacity & 0x8000000000000000)) { char* pOld = pData; sub_0000000140B3AC60()->Free(pOld); } }
};

// The variable's flags, and its value where that has a class of its own: both are copied into the constructor's arguments.
struct Flags_14129F5B0
{
    int n;
    Flags_14129F5B0(const Flags_14129F5B0& tOther) : n(tOther.n) {}
};
struct Value_14129F5B0
{
    int n;
    Value_14129F5B0(const Value_14129F5B0& tOther) : n(tOther.n) {}
};
// A console variable: its value and its default.
struct Var_14129F5B0 : VarBase_14129F5B0
{
    int nValue;                          // 0x178
    int nDefault;
    __forceinline Var_14129F5B0(const Key_14129F5B0& tName, const Key_14129F5B0& tHelp, Value_14129F5B0 n, Flags_14129F5B0 tFlags)
        : VarBase_14129F5B0(tName, tHelp, Text_14129F5B0("tdlt", 4), Text_14129F5B0("tdlt", 4), tFlags.n)
    {
        nValue = n.n;
        nDefault = n.n;
        pVtbl = g_000000014170A528;
        sub_000000014129A780(&nDefault, &tStats, nMode);
        { Bound_14129F5B0 t(g_000000014170A168, this); sub_0000000141095C00((PayloadSlot_141095C00*)&t, (PayloadSlot_141095C00*)&tPrint); }
        { Bound_14129F5B0 t(g_000000014170A2D0, this); sub_0000000141095C00((PayloadSlot_141095C00*)&t, (PayloadSlot_141095C00*)&tParse); }
    }
};
// The reference counts with the variable behind them, as a shared pointer allocates them together.
struct Block_14129F5B0
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Var_14129F5B0 tVar;                     // 0x10

    Block_14129F5B0(const Key_14129F5B0& tName, const Key_14129F5B0& tHelp, const Value_14129F5B0& n, const Flags_14129F5B0& nFlags);
};

// 0x000000014129F5B0
Block_14129F5B0::Block_14129F5B0(const Key_14129F5B0& tName, const Key_14129F5B0& tHelp, const Value_14129F5B0& n, const Flags_14129F5B0& nFlags)
    : pVtbl(g_0000000141709BC8), nUses(1), nWeaks(1), tVar(tName, tHelp, n, nFlags)
{
}
