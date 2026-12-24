#include <new>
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

struct Stats_14129A010
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};
void sub_000000014129A010(const unsigned char* pSample, Stats_14129A010* pStats, int nMode);   // 0x000000014129A010
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct PayloadSlot_141095C00;
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther);   // 0x0000000141095C00
extern void* g_0000000141709BC8[];   // 0x0000000141709BC8
extern void* g_000000014170A838[];   // 0x000000014170A838
extern void* g_000000014170A330[];   // 0x000000014170A330
extern void* g_000000014170A270[];   // 0x000000014170A270

struct ICallable_14129EA60
{
    virtual void Destroy(int nFlags);
};
// A function object made from a method bound to its variable.  Bit 0 set means a heap pointer, clear means the object lives here.
struct Bound_14129EA60
{
    union { unsigned long long nValue; const void* pVtbl; unsigned char bOnHeap : 1; };
    void* pOwner;
    char aRest[0x18];
    Bound_14129EA60(const void* pTable, void* p) { pVtbl = pTable; pOwner = p; }
    ICallable_14129EA60* Get() { return bOnHeap ? (ICallable_14129EA60*)(nValue & ~1ull) : (ICallable_14129EA60*)this; }
    ~Bound_14129EA60()
    {
        ICallable_14129EA60* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct Function_14129EA60 { unsigned long long nValue; char aStorage[0x20]; };
struct Key_14129EA60 { const char* data; unsigned long long size; };

struct VarBase_14129EA60
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0xB8 - 0x08];
    Stats_14129A010 tStats;                 // 0xB8
    char _unk0xD8[0x120 - 0xD8];
    int nMode;                              // 0x120
    char _unk0x124[4];
    Function_14129EA60 tPrint;              // 0x128
    Function_14129EA60 tParse;              // 0x150
    VarBase_14129EA60(const Key_14129EA60& tName, const Key_14129EA60& tHelp, const String_1400357E0& tType, const String_1400357E0& tKind, int nFlags);   // 0x0000000141298890
};
struct Text_14129EA60 : String_1400357E0
{
    Text_14129EA60(const char* p, unsigned long long n) { sub_000000014005CDB0(this, p, n); }
    ~Text_14129EA60() { if (!(nCapacity & 0x8000000000000000)) { char* pOld = pData; sub_0000000140B3AC60()->Free(pOld); } }
};

// The variable's flags, and its value where that has a class of its own: both are copied into the constructor's arguments.
struct Flags_14129EA60
{
    int n;
    Flags_14129EA60(const Flags_14129EA60& tOther) : n(tOther.n) {}
};

// A console variable: its value and its default.
struct Var_14129EA60 : VarBase_14129EA60
{
    unsigned char nValue;                          // 0x178
    unsigned char nDefault;
    __forceinline Var_14129EA60(const Key_14129EA60& tName, const Key_14129EA60& tHelp, unsigned char n, Flags_14129EA60 tFlags)
        : VarBase_14129EA60(tName, tHelp, Text_14129EA60("u8", 2), Text_14129EA60("u8_at", 5), tFlags.n)
    {
        pVtbl = g_000000014170A838; new (&nValue) unsigned char(n); new (&nDefault) unsigned char(n);
        sub_000000014129A010((const unsigned char*)&nDefault, &tStats, nMode);
        { Bound_14129EA60 t(g_000000014170A330, this); sub_0000000141095C00((PayloadSlot_141095C00*)&t, (PayloadSlot_141095C00*)&tPrint); }
        { Bound_14129EA60 t(g_000000014170A270, this); sub_0000000141095C00((PayloadSlot_141095C00*)&t, (PayloadSlot_141095C00*)&tParse); }
    }
};
// The reference counts with the variable behind them, as a shared pointer allocates them together.
struct Block_14129EA60
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Var_14129EA60 tVar;                     // 0x10

    Block_14129EA60(const Key_14129EA60& tName, const Key_14129EA60& tHelp, const unsigned char& n, const Flags_14129EA60& nFlags);
};

// 0x000000014129EA60
Block_14129EA60::Block_14129EA60(const Key_14129EA60& tName, const Key_14129EA60& tHelp, const unsigned char& n, const Flags_14129EA60& nFlags)
    : pVtbl(g_0000000141709BC8), nUses(1), nWeaks(1), tVar(tName, tHelp, n, nFlags)
{
}
