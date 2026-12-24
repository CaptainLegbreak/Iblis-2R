// The web server's constructor: registers its three settings (largest upload, web socket pings, largest pending write)
// with the console variables, starts with empty callbacks and hash maps, then fills the parser's callback table.
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; pData[0] = 0; }
    explicit String_1400357E0(int) {   // without the closing zero, which the owner writes
        nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; }
    String_1400357E0(const char* pText, unsigned long long nLength);
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
inline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }

struct SharedPtr_1413162E0
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    SharedPtr_1413162E0() : pObject(nullptr), pRep(nullptr) {}
};
struct Key_1400845E0;
struct Shared_14129AA90;
struct Shared_141299620;
struct Registries_1413162E0
{
    void sub_0000000141299620(const Key_1400845E0& tName, const Key_1400845E0& tHelp, unsigned long long nValue, int nFlags, Shared_141299620& tOut);   // 0x0000000141299620
    void sub_000000014129AA90(const Key_1400845E0& tName, const Key_1400845E0& tHelp, bool bValue, int nType, Shared_14129AA90& tOut);   // 0x000000014129AA90
};
Registries_1413162E0* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs returns the console variable registries; its argument is unused

// A console variable: a shared reference to its record.
inline void Register_1413162E0(const String_1400357E0& tName, const String_1400357E0& tHelp, unsigned int nValue, SharedPtr_1413162E0& tOut)
{
    tOut = SharedPtr_1413162E0();
    Registries_1413162E0* pRegistries = sub_00000001412959D0();
    pRegistries->sub_0000000141299620(*(const Key_1400845E0*)&tName, *(const Key_1400845E0*)&tHelp, nValue, 0x11, *(Shared_141299620*)&tOut);
}
inline void Register_1413162E0(const String_1400357E0& tName, const String_1400357E0& tHelp, bool nValue, SharedPtr_1413162E0& tOut)
{
    tOut = SharedPtr_1413162E0();
    Registries_1413162E0* pRegistries = sub_00000001412959D0();
    pRegistries->sub_000000014129AA90(*(const Key_1400845E0*)&tName, *(const Key_1400845E0*)&tHelp, nValue, 0x11, *(Shared_14129AA90*)&tOut);
}
struct Setting_1413162E0
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    template <unsigned N, unsigned M, class T> Setting_1413162E0(const char (&szName)[N], const char (&szHelp)[M], T nValue)
    {
        Register_1413162E0(String_1400357E0(szName, N - 1), String_1400357E0(szHelp, M - 1), nValue, *(SharedPtr_1413162E0*)this);
    }
};
// A callback slot: bit 0 set means a heap pointer (1 alone is empty), clear means the object lives in the slot.
struct Callback_1413162E0
{
    unsigned long long nValue;
    int aStorage[8];

    Callback_1413162E0()
    {
        for (int i = 0; i < 8; ++i)
            aStorage[i] = 0;
        nValue = 1;
    }
};
struct Map_1413162E0
{
    unsigned long long nBucketCount;        // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Map_1413162E0() { nBucketCount = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
};
struct Address_1413162E0
{
    int nType;                              // 0x00
    String_1400357E0 tName;                 // 0x08

    Address_1413162E0() : tName(0) { nType = 1; tName.pData[0] = 0; }
};

struct Server_1413162E0
{
    void* pLoop;                            // 0x000
    void* p008;                             // 0x008
    void* p010;                             // 0x010
    SharedPtr_1413162E0 tSettings;          // 0x018
    Setting_1413162E0 tMaxPostSize;         // 0x028
    Setting_1413162E0 tEnablePingCheck;     // 0x038
    Setting_1413162E0 tMaxPendingWrite;     // 0x048
    Callback_1413162E0 tCallback58;         // 0x058
    Callback_1413162E0 tCallback80;         // 0x080
    Callback_1413162E0 tCallbackA8;         // 0x0A8
    Map_1413162E0 tRoutes;                  // 0x0D0
    Address_1413162E0 tAddress;             // 0x0F0
    Callback_1413162E0 tCallback120;        // 0x120
    SharedPtr_1413162E0 tStats;             // 0x148
    Map_1413162E0 tPeers;                   // 0x158
    Map_1413162E0 tMap178;                  // 0x178
    Map_1413162E0 tProtocols;               // 0x198
    void* pTimer;                           // 0x1B8
    Map_1413162E0 tPending;                 // 0x1C0
    void* p1E0;                             // 0x1E0

    Server_1413162E0(void* pTheLoop, void* p2, void* p3);
};
struct Owner_141317C30;
void sub_0000000141317C30(Owner_141317C30* pThis);   // 0x0000000141317C30

// 0x00000001413162E0
Server_1413162E0::Server_1413162E0(void* pTheLoop, void* p2, void* p3)
    : pLoop(pTheLoop), p008(p2), p010(p3),
      tMaxPostSize("Http.MaxPostSize", "", 0x200000u),
      tEnablePingCheck("WebSocket.EnablePingCheck", "", true),
      tMaxPendingWrite("Http.MaxPendingWriteSize", "", 0x6400000u),
      pTimer(nullptr), p1E0(nullptr)
{
    sub_0000000141317C30((Owner_141317C30*)this);
}
