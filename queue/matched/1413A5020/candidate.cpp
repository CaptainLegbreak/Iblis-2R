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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; pData[0] = 0; }
    explicit String_140035890(int) {   // without the closing zero, which the owner writes
        nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; }
    String_140035890(const char* pText, unsigned long long nLength);
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
inline String_140035890::String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }

struct SharedPtr_1413A5020
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    SharedPtr_1413A5020() : pObject(nullptr), pRep(nullptr) {}
};
struct Key_140095180;
struct Shared_141321040;
struct Shared_14131FBD0;
struct Registries_1413A5020
{
    void sub_000000014131FBD0(const Key_140095180& tName, const Key_140095180& tHelp, unsigned long long nValue, int nFlags, Shared_14131FBD0& tOut);   // 0x000000014131FBD0
    void sub_0000000141321040(const Key_140095180& tName, const Key_140095180& tHelp, bool bValue, int nType, Shared_141321040& tOut);   // 0x0000000141321040
};
Registries_1413A5020* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs returns the console variable registries; its argument is unused

// A console variable: a shared reference to its record.
inline void Register_1413A5020(const String_140035890& tName, const String_140035890& tHelp, unsigned int nValue, SharedPtr_1413A5020& tOut)
{
    tOut = SharedPtr_1413A5020();
    Registries_1413A5020* pRegistries = sub_000000014131BF80();
    pRegistries->sub_000000014131FBD0(*(const Key_140095180*)&tName, *(const Key_140095180*)&tHelp, nValue, 0x11, *(Shared_14131FBD0*)&tOut);
}
inline void Register_1413A5020(const String_140035890& tName, const String_140035890& tHelp, bool nValue, SharedPtr_1413A5020& tOut)
{
    tOut = SharedPtr_1413A5020();
    Registries_1413A5020* pRegistries = sub_000000014131BF80();
    pRegistries->sub_0000000141321040(*(const Key_140095180*)&tName, *(const Key_140095180*)&tHelp, nValue, 0x11, *(Shared_141321040*)&tOut);
}
struct Setting_1413A5020
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    template <unsigned N, unsigned M, class T> Setting_1413A5020(const char (&szName)[N], const char (&szHelp)[M], T nValue)
    {
        Register_1413A5020(String_140035890(szName, N - 1), String_140035890(szHelp, M - 1), nValue, *(SharedPtr_1413A5020*)this);
    }
};
// A callback slot: bit 0 set means a heap pointer (1 alone is empty), clear means the object lives in the slot.
struct Callback_1413A5020
{
    unsigned long long nValue;
    int aStorage[8];

    Callback_1413A5020()
    {
        for (int i = 0; i < 8; ++i)
            aStorage[i] = 0;
        nValue = 1;
    }
};
struct Map_1413A5020
{
    unsigned long long nBucketCount;        // 0x00
    void** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Map_1413A5020() { nBucketCount = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
};
struct Address_1413A5020
{
    int nType;                              // 0x00
    String_140035890 tName;                 // 0x08

    Address_1413A5020() : tName(0) { nType = 1; tName.pData[0] = 0; }
};

struct Server_1413A5020
{
    void* pLoop;                            // 0x000
    void* p008;                             // 0x008
    void* p010;                             // 0x010
    SharedPtr_1413A5020 tSettings;          // 0x018
    Setting_1413A5020 tMaxPostSize;         // 0x028
    Setting_1413A5020 tEnablePingCheck;     // 0x038
    Setting_1413A5020 tMaxPendingWrite;     // 0x048
    Callback_1413A5020 tCallback58;         // 0x058
    Callback_1413A5020 tCallback80;         // 0x080
    Callback_1413A5020 tCallbackA8;         // 0x0A8
    Map_1413A5020 tRoutes;                  // 0x0D0
    Address_1413A5020 tAddress;             // 0x0F0
    Callback_1413A5020 tCallback120;        // 0x120
    SharedPtr_1413A5020 tStats;             // 0x148
    Map_1413A5020 tPeers;                   // 0x158
    Map_1413A5020 tMap178;                  // 0x178
    Map_1413A5020 tProtocols;               // 0x198
    void* pTimer;                           // 0x1B8
    Map_1413A5020 tPending;                 // 0x1C0
    void* p1E0;                             // 0x1E0

    Server_1413A5020(void* pTheLoop, void* p2, void* p3);
};
struct Owner_1413A6970;
void sub_00000001413A6970(Owner_1413A6970* pThis);   // 0x00000001413A6970

// 0x00000001413A5020
Server_1413A5020::Server_1413A5020(void* pTheLoop, void* p2, void* p3)
    : pLoop(pTheLoop), p008(p2), p010(p3),
      tMaxPostSize("Http.MaxPostSize", "", 0x200000u),
      tEnablePingCheck("WebSocket.EnablePingCheck", "", true),
      tMaxPendingWrite("Http.MaxPendingWriteSize", "", 0x6400000u),
      pTimer(nullptr), p1E0(nullptr)
{
    sub_00000001413A6970((Owner_1413A6970*)this);
}
