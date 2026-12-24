// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
// Where a message comes from or goes to.
struct Host_1413465A0
{
    int n00;                                // 0x00
    Text_1413A0190 tText;                   // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                   // 0x34

    unsigned int GetAddress();   // 0x00000001413465A0
};
struct Entry_14137A280
{
    int n00;                                // 0x00
    Text_1413A0190 tFirst;                  // 0x08
    int n30;                                // 0x30
    short n34;                              // 0x34
    int n38;                                // 0x38
    Text_1413A0190 tSecond;                 // 0x40
    int n68;                                // 0x68
    short n6C;                              // 0x6C
    Text_1413A0190 tThird;                  // 0x70
    unsigned int nTime;                     // 0x98

    Entry_14137A280();   // 0x000000014137A280
    __forceinline void SetFrom(const Host_1413465A0& t)
    {
        n00 = t.n00;
        ((String_140035890*)&tFirst)->assign(t.tText.pData, t.tText.nSize);
        n30 = t.n30;
        n34 = t.nPort;
    }
};
struct Entries
{
    void sub_0000000141382430(const Entry_14137A280* pEntry);   // 0x0000000141382430
};
struct Peers
{
    void sub_00000001413A0570(unsigned int nAddress, unsigned short nPort, const StringView& tText);   // 0x00000001413A0570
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

    void Invoke(Host_1413465A0 tFrom, const char* pText, unsigned long long nLength) const;
};

// A message came: keeps a copy while recording, and hands it on.
// 0x0000000141379B30
void OnMessage::Invoke(Host_1413465A0 tFrom, const char* pText, unsigned long long nLength) const
{
    if (pNetwork->bRecording)
    {
        Entry_14137A280 tEntry;
        tEntry.SetFrom(tFrom);
        {
            Text_1413A0190 tText(pText, nLength);
            ((String_140088E90*)&tEntry.tThird)->MoveFrom((String_140088E90&)tText);
        }
        pNetwork->tEntries.sub_0000000141382430(&tEntry);
    }
    pNetwork->tPeers.sub_00000001413A0570(tFrom.GetAddress(), tFrom.nPort, StringView{ pText, nLength });
}
