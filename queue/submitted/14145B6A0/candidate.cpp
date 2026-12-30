// iblis: std:c++17
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nValue, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
int sub_000000014016A0F0(char* szBuffer, const char* szFormat, ...);   // 0x000000014016A0F0

struct IRefCount
{
    virtual void Slot0();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0c

    // Takes a use, unless the last one is gone.
    __forceinline bool TryAddRef()
    {
        long n = nUses;
        while (n)
        {
            const long nSeen = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nSeen == n)
                return true;
            n = nSeen;
        }
        return false;
    }
};
struct Weak
{
    void* pObject;                          // 0x00
    IRefCount* pRep;                        // 0x08
};
struct Shared
{
    void* pObject;                          // 0x00
    IRefCount* pRep;                        // 0x08

    __forceinline explicit Shared(const Weak& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->TryAddRef())
            pObject = nullptr;
    }
};
struct Text
{
    const char* pData;                      // 0x00
};
struct String
{
    char a[0x28];

    __forceinline explicit String(const char* pText) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, *pText ? strlen(pText) : 0); }
};
struct Program_14145B6A0
{
    char a00[0x38];
    const Text* pName;                      // 0x38
};
struct Message_14145B6A0
{
    char a00[0x38];
    const Program_14145B6A0* pProgram;      // 0x38

    __forceinline const Program_14145B6A0& program() const;
};
struct Deletable_0000000141482FB0;
extern Deletable_0000000141482FB0* Context_default_instance_;   // 0x0000000141D22130
__forceinline const Program_14145B6A0& Message_14145B6A0::program() const { return pProgram ? *pProgram : *reinterpret_cast<const Message_14145B6A0*>(Context_default_instance_)->pProgram; }

struct Parts_1414705D0
{
    char a[0x28];

    Parts_1414705D0(const Message_14145B6A0& tMessage);   // 0x00000001414705D0
};
struct Config_14145B6A0
{
    bool bClient;                           // 0x000
    char a001[0x217];
    Weak tOwner;                            // 0x218
};
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
extern const char g_0000000141732BB0[];   // 0x0000000141732BB0

struct Counts
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0c

    __forceinline Counts() { nUses = 1; pVtbl = g_0000000141645AF8; nWeaks = 1; }
};
__forceinline String MakeName(const Config_14145B6A0& tConfig, const Message_14145B6A0& tMessage, const Text& tPrefix)
{
    char szName[0x100];
    sub_000000014016A0F0(szName, "%s/%s/%s", tPrefix.pData, tMessage.program().pName->pData, tConfig.bClient ? "client" : "server");
    return String(szName);
}
struct Metrics_14145B6A0
{
    const void* pVtbl;                      // 0x00
    String tName;                           // 0x08
    Parts_1414705D0 tParts;                 // 0x30
    Shared tClock;                          // 0x58
    Shared tOwner;                          // 0x68

    __forceinline Metrics_14145B6A0(const Config_14145B6A0& tConfig, const Message_14145B6A0& tMessage, const Text& tPrefix, const Weak& tTheClock)
        : pVtbl(g_0000000141732BB0), tName(MakeName(tConfig, tMessage, tPrefix)), tParts(tMessage), tClock(tTheClock), tOwner(tConfig.tOwner) {}
};
// The make_shared control block: counts, then the object in place.
struct Block_14145B6A0 : Counts
{
    Metrics_14145B6A0 tObject;              // 0x10

    Block_14145B6A0(const Config_14145B6A0& tConfig, const Message_14145B6A0& tMessage, const Text& tPrefix, const Weak& tClock);
};

// Builds the named object in its control block and takes uses of its clock and owner.
// 0x000000014145B6A0
Block_14145B6A0::Block_14145B6A0(const Config_14145B6A0& tConfig, const Message_14145B6A0& tMessage, const Text& tPrefix, const Weak& tClock)
    : Counts(), tObject(tConfig, tMessage, tPrefix, tClock)
{
}
