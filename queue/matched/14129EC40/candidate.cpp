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

struct Stats_14129A2B0
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};
void sub_000000014129A2B0(const unsigned int* pSample, Stats_14129A2B0* pStats, int nMode);   // 0x000000014129A2B0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct PayloadSlot_141095C00;
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther);   // 0x0000000141095C00
extern void* g_0000000141709BC8[];   // 0x0000000141709BC8
extern void* g_000000014170A820[];   // 0x000000014170A820
extern void* g_000000014170A1E0[];   // 0x000000014170A1E0
extern void* g_000000014170A360[];   // 0x000000014170A360

struct ICallable_14129EC40
{
    virtual void Destroy(int nFlags);
};
// A function object made from a method bound to its variable.  Bit 0 set means a heap pointer, clear means the object lives here.
struct Bound_14129EC40
{
    union { unsigned long long nValue; const void* pVtbl; unsigned char bOnHeap : 1; };
    void* pOwner;
    char aRest[0x18];
    Bound_14129EC40(const void* pTable, void* p) { pVtbl = pTable; pOwner = p; }
    ICallable_14129EC40* Get() { return bOnHeap ? (ICallable_14129EC40*)(nValue & ~1ull) : (ICallable_14129EC40*)this; }
    ~Bound_14129EC40()
    {
        ICallable_14129EC40* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct Function_14129EC40 { unsigned long long nValue; char aStorage[0x20]; };
struct Key_14129EC40 { const char* data; unsigned long long size; };

struct VarBase_14129EC40
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0xB8 - 0x08];
    Stats_14129A2B0 tStats;                 // 0xB8
    char _unk0xD8[0x120 - 0xD8];
    int nMode;                              // 0x120
    char _unk0x124[4];
    Function_14129EC40 tPrint;              // 0x128
    Function_14129EC40 tParse;              // 0x150
    VarBase_14129EC40(const Key_14129EC40& tName, const Key_14129EC40& tHelp, const String_1400357E0& tType, const String_1400357E0& tKind, int nFlags);   // 0x0000000141298890
};
struct Text_14129EC40 : String_1400357E0
{
    Text_14129EC40(const char* p, unsigned long long n) { sub_000000014005CDB0(this, p, n); }
    ~Text_14129EC40() { if (!(nCapacity & 0x8000000000000000)) { char* pOld = pData; sub_0000000140B3AC60()->Free(pOld); } }
};

// The variable's flags, and its value where that has a class of its own: both are copied into the constructor's arguments.
struct Flags_14129EC40
{
    int n;
    Flags_14129EC40(const Flags_14129EC40& tOther) : n(tOther.n) {}
};

// A console variable: its value and its default.
struct Var_14129EC40 : VarBase_14129EC40
{
    unsigned int nValue;                          // 0x178
    unsigned int nDefault;
    __forceinline Var_14129EC40(const Key_14129EC40& tName, const Key_14129EC40& tHelp, unsigned int n, Flags_14129EC40 tFlags)
        : VarBase_14129EC40(tName, tHelp, Text_14129EC40("u32", 3), Text_14129EC40("u32", 3), tFlags.n)
    {
        pVtbl = g_000000014170A820;
        nDefault = n;
        nValue = n;
        sub_000000014129A2B0(&nDefault, &tStats, nMode);
        { Bound_14129EC40 t(g_000000014170A1E0, this); sub_0000000141095C00((PayloadSlot_141095C00*)&t, (PayloadSlot_141095C00*)&tPrint); }
        { Bound_14129EC40 t(g_000000014170A360, this); sub_0000000141095C00((PayloadSlot_141095C00*)&t, (PayloadSlot_141095C00*)&tParse); }
    }
};
// The reference counts with the variable behind them, as a shared pointer allocates them together.
struct Block_14129EC40
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Var_14129EC40 tVar;                     // 0x10

    Block_14129EC40(const Key_14129EC40& tName, const Key_14129EC40& tHelp, const unsigned int& n, const Flags_14129EC40& nFlags);
};

// 0x000000014129EC40
Block_14129EC40::Block_14129EC40(const Key_14129EC40& tName, const Key_14129EC40& tHelp, const unsigned int& n, const Flags_14129EC40& nFlags)
    : pVtbl(g_0000000141709BC8), nUses(1), nWeaks(1), tVar(tName, tHelp, n, nFlags)
{
}
