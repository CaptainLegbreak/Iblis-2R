// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
// Where a message comes from or goes to.
struct Host_1412BF8B0
{
    int n00;                                // 0x00
    Text_141311330 tText;                   // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                   // 0x34

    unsigned int GetAddress();   // 0x00000001412BF8B0
};
struct Entry_1412EBA20
{
    int n00;                                // 0x00
    Text_141311330 tFirst;                  // 0x08
    int n30;                                // 0x30
    short n34;                              // 0x34
    int n38;                                // 0x38
    Text_141311330 tSecond;                 // 0x40
    int n68;                                // 0x68
    short n6C;                              // 0x6C
    Text_141311330 tThird;                  // 0x70
    unsigned int nTime;                     // 0x98

    Entry_1412EBA20();   // 0x00000001412EBA20
    __forceinline void SetFrom(const Host_1412BF8B0& t)
    {
        n00 = t.n00;
        ((String_1400357E0*)&tFirst)->assign(t.tText.pData, t.tText.nSize);
        n30 = t.n30;
        n34 = t.nPort;
    }
};
struct Entries
{
    void sub_00000001412F3BE0(const Entry_1412EBA20* pEntry);   // 0x00000001412F3BE0
};
struct Peers
{
    void sub_0000000141311700(unsigned int nAddress, unsigned short nPort, const StringView& tText);   // 0x0000000141311700
};
struct Network
{
    char a00[0x68];
    Peers tPeers;                           // 0x068
    char a69[0x3C0 - 0x69];
    Entries tEntries;                       // 0x3C0
    char a3C1[0x3D8 - 0x3C1];
    bool bRecording;                        // 0x3D8
};
struct OnMessage
{
    void* pUnused;                          // 0x00
    Network* pNetwork;                      // 0x08

    void Invoke(Host_1412BF8B0 tFrom, const char* pText, unsigned long long nLength) const;
};

// A message came: keeps a copy while recording, and hands it on.
// 0x00000001412EB2D0
void OnMessage::Invoke(Host_1412BF8B0 tFrom, const char* pText, unsigned long long nLength) const
{
    if (pNetwork->bRecording)
    {
        Entry_1412EBA20 tEntry;
        tEntry.SetFrom(tFrom);
        {
            Text_141311330 tText(pText, nLength);
            ((String_14007A040*)&tEntry.tThird)->MoveFrom((String_14007A040&)tText);
        }
        pNetwork->tEntries.sub_00000001412F3BE0(&tEntry);
    }
    pNetwork->tPeers.sub_0000000141311700(tFrom.GetAddress(), tFrom.nPort, StringView{ pText, nLength });
}
