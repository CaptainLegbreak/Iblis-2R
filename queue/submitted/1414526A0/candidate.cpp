// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0c

    __forceinline bool TryAddUse()
    {
        long n = nUses;
        while (n != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nOld == n)
                return true;
            n = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline String()
    {
        nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
    __forceinline String(const String& t) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), t.pData, t.nSize); }
};
struct Message_0000000141489AA0
{
    const void* pVtbl;                      // 0x00
    String tName;                           // 0x08
    char a30[0xa8 - 0x30];

    __forceinline Message_0000000141489AA0(const Message_0000000141489AA0& t);
    void MergeFrom(const Message_0000000141489AA0& from);   // 0x0000000141489AA0
};
struct Object_14133A700;
void sub_0000000141488190(Object_14133A700* pObject);   // 0x0000000141488190
// iblis: differs this unit's own view of the types; same registers and sizes
extern const char g_00000001417339E8[];   // 0x00000001417339E8

__forceinline Message_0000000141489AA0::Message_0000000141489AA0(const Message_0000000141489AA0& t) : pVtbl(g_00000001417339E8)
{
    sub_0000000141488190(reinterpret_cast<Object_14133A700*>(this));
    MergeFrom(t);
}
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
struct Storage_14006E5A0
{
    unsigned long long aWords[4];               // 0x00
};
struct Function_1414526A0
{
    Storage_14006E5A0 tStorage;                 // 0x00
    unsigned long long n20;                     // 0x20: not copied

    __forceinline Function_1414526A0(const Function_1414526A0& t)
    {
        tStorage.aWords[0] = 1;
        sub_000000014006E5A0(&tStorage, const_cast<Storage_14006E5A0*>(&t.tStorage));
    }
};
template <class T>
struct Kept
{
    T* pObject;                                 // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline Kept(const Kept& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->TryAddUse())
            pObject = nullptr;
    }
};
struct Config_1414526A0
{
    bool b000;                                  // 0x000
    bool b001;                                  // 0x001
    int n004;                                   // 0x004
    int n008;                                   // 0x008
    int n00C;                                   // 0x00c
    Message_0000000141489AA0 tMessage;          // 0x010
    bool b0B8;                                  // 0x0b8
    int n0BC;                                   // 0x0bc
    int n0C0;                                   // 0x0c0
    int n0C4;                                   // 0x0c4
    int n0C8;                                   // 0x0c8
    String t0D0;                                // 0x0d0
    int n0F8;                                   // 0x0f8
    int n0FC;                                   // 0x0fc
    bool b100;                                  // 0x100
    int n104;                                   // 0x104: not copied
    int n108;                                   // 0x108
    int n10C;                                   // 0x10c
    int n110;                                   // 0x110
    int n114;                                   // 0x114
    bool b118;                                  // 0x118
    String t120;                                // 0x120
    bool b148;                                  // 0x148
    char a149[7];
    bool b150;                                  // 0x150
    unsigned long long n158;                    // 0x158
    unsigned long long n160;                    // 0x160
    unsigned long long n168;                    // 0x168
    Function_1414526A0 t170;                    // 0x170
    Function_1414526A0 t198;                    // 0x198
    int n1C0;                                   // 0x1c0
    unsigned long long n1C8;                    // 0x1c8
    bool b1D0;                                  // 0x1d0
    unsigned long long n1D8;                    // 0x1d8
    unsigned long long n1E0;                    // 0x1e0
    Kept<void> t1E8;                            // 0x1e8
    Kept<void> t1F8;                            // 0x1f8
    Kept<void> t208;                            // 0x208
    Kept<void> t218;                            // 0x218

    Config_1414526A0(const Config_1414526A0& t);
};
static_assert(sizeof(Config_1414526A0) == 0x228, "size");
// The copy constructor.
// 0x00000001414526A0
Config_1414526A0::Config_1414526A0(const Config_1414526A0& t)
    : b000(t.b000), b001(t.b001), n004(t.n004), n008(t.n008), n00C(t.n00C),
      tMessage(t.tMessage), b0B8(t.b0B8), n0BC(t.n0BC), n0C0(t.n0C0), n0C4(t.n0C4),
      n0C8(t.n0C8), t0D0(t.t0D0), n0F8(t.n0F8), n0FC(t.n0FC), b100(t.b100),
      n108(t.n108), n10C(t.n10C), n110(t.n110), n114(t.n114), b118(t.b118),
      t120(t.t120), b148(t.b148), b150(t.b150), n158(t.n158), n160(t.n160),
      n168(t.n168), t170(t.t170), t198(t.t198), n1C0(t.n1C0), n1C8(t.n1C8),
      b1D0(t.b1D0), n1D8(t.n1D8), n1E0(t.n1E0), t1E8(t.t1E8), t1F8(t.t1F8),
      t208(t.t208), t218(t.t218)
{
}
