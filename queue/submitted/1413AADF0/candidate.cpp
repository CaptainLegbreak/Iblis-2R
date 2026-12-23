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

// The value that a setting starts with.
struct Value_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the text is not owned
    char aBuffer[0x10];                     // 0x18

    __forceinline Value_1413A0190() : pData(aBuffer), nCapacity(0x800000000000000FLL) { nSize = 0; pData[0] = 0; }
    __forceinline Value_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Value_1413A0190(const Value_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Value_1413A0190()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};
struct ConfigVar_1413A0190;
struct Registry_1413A0190
{
    void sub_0000000141321270(const Text_1413A0190& tName, const Text_1413A0190& tDescription, Value_1413A0190 tDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321270
    void sub_0000000141320630(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned int nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320630
    void sub_0000000141320DA0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, double fDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141320DA0
    void sub_0000000141321040(const Text_1413A0190& tName, const Text_1413A0190& tDescription, bool bDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x0000000141321040
    void sub_000000014131FBD0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x000000014131FBD0
    void sub_00000001413214B0(const Text_1413A0190& tName, const Text_1413A0190& tDescription, unsigned long long nDefault, int nFlags, ConfigVar_1413A0190* pVar);   // 0x00000001413214B0
};
void* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
template <class T>
struct Atomic
{
    T volatile tValue;
    __forceinline operator T() const { return tValue; }
};
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

// A setting's value, shared by all that look at it.
struct State_1413A0190
{
    char aUnk00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char aUnkAC[0x178 - 0xAC];
    unsigned char n178;                     // 0x178
    bool bValue;                            // 0x179
    char aUnk17A[0x1A0 - 0x17A];
    StringView tText;                       // 0x1A0
};
// A setting that is looked up by name.
struct ConfigVar_1413A0190
{
    State_1413A0190* pState;               // 0x00
    void* pCounts;                          // 0x08

    __forceinline const State_1413A0190* Get() const
    {
        if (pState && (bool)((pState->nFlags >> 4) & 1) && (*(Atomic<long long>*)&g_0000000141EBD620))
            GetCurrentThreadId();
        return pState;
    }

    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, Value_1413A0190 tDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141321270(tName, tDescription, tDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned int& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320630(tName, tDescription, nDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const double& fDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141320DA0(tName, tDescription, fDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const bool& bDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_0000000141321040(tName, tDescription, bDefault, nFlags, this);
    }
    __forceinline ConfigVar_1413A0190(const Text_1413A0190& tName, const unsigned long long& nDefault, const Text_1413A0190& tDescription, int nFlags) : pState(nullptr), pCounts(nullptr)
    {
        ((Registry_1413A0190*)sub_000000014131BF80())->sub_000000014131FBD0(tName, tDescription, nDefault, nFlags, this);
    }
};

extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)
struct Sink_Log
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_Log
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_Log* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_Log
{
    void* aData[0x11];

    Writer_Log();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_Log
{
    Category_Log** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_Log tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_Log(Category_Log*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_Log();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
__forceinline int MinLevel_Log()
{
    Category_Log* pCategory = (*(Category_Log**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && (*(Atomic<long long>*)&g_0000000141EBD620))
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
__forceinline bool IsLogged_Log(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_Log() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_Log if (IsLogged_Log(4)) *LogMessage_Log((*(Category_Log**)g_0000000141EBD570), 4, "", 0).Stream()

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const Text_1413A0190& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
struct Counts_Weak
{
    virtual ~Counts_Weak();
    virtual void Slot1();
    virtual void DestroyObject();
    virtual void DestroySelf();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeak;                 // 0x0C

    __forceinline bool TryAdd()
    {
        int nHave;
        do
        {
            nHave = nUses.load();
            if (nHave == 0)
                return false;
        } while (!nUses.compare_exchange_weak(nHave, nHave + 1));
        return true;
    }
    __forceinline void Release()
    {
        if (nUses.fetch_add(-1) == 1)
        {
            DestroyObject();
            if (nWeak.fetch_add(-1) + -1 == 0)
                DestroySelf();
        }
    }
};
struct Client_1413ABC80
{
    virtual bool IsConnected();
    virtual void Close();
};
Text_1413A0190 sub_00000001413AA450(Client_1413ABC80* pClient);   // 0x00000001413AA450
// iblis: differs written as the function that returns the string, which is the same call
void sub_00000001413AFC60(String_140035890* pText);   // 0x00000001413AFC60

// The other end's address, as text.
struct Endpoint
{
    Text_1413A0190 sub_00000001413463A0() const;   // 0x00000001413463A0
    // iblis: differs the string type that the unit already has
};
struct Socket
{
    char a00[0x78];
    Endpoint tRemote;                       // 0x78
};
struct SharedPtr_1415DB2C0 { void* pObject; void* pCounts; };
extern SharedPtr_1415DB2C0 g_0000000141EBD640;   // 0x0000000141EBD640

// Addresses are made anonymous when the setting asks for it.
__forceinline Text_1413A0190 Shown(const Endpoint& tEndpoint)
{
    Text_1413A0190 tText = tEndpoint.sub_00000001413463A0();
    if (tText.nSize && ((const ConfigVar_1413A0190&)g_0000000141EBD640).Get()->bValue)
        sub_00000001413AFC60((String_140035890*)&tText);
    return tText;
}
struct WeakClient
{
    Client_1413ABC80* pObject;              // 0x00
    Counts_Weak* pCounts;                   // 0x08
};
struct SharedClient
{
    Client_1413ABC80* pObject;
    Counts_Weak* pCounts;

    __forceinline SharedClient(const WeakClient& t) : pObject(nullptr), pCounts(nullptr)
    {
        if (t.pCounts && t.pCounts->TryAdd())
        {
            pObject = t.pObject;
            pCounts = t.pCounts;
        }
    }
    __forceinline ~SharedClient() { if (pCounts) pCounts->Release(); }
};
// A client that was still there, for as long as this lives.
struct HeldClient
{
    Client_1413ABC80* pObject;
    Counts_Weak* pCounts;

    __forceinline HeldClient(Client_1413ABC80* p, Counts_Weak* pTheCounts) : pObject(p), pCounts(pTheCounts) {}
    __forceinline ~HeldClient() { pCounts->Release(); }
};
struct Settings
{
    char a00[0x38];
    ConfigVar_1413A0190 tCheckPongs;        // 0x38
};
struct Connection
{
    Settings* pSettings;                    // 0x00
    char a08[0x80 - 0x08];
    WeakClient tClient;                     // 0x80
    char a90[0xA0 - 0x90];
    Socket* pSocket;                        // 0xA0
    char aA8[0xC8 - 0xA8];
    long long nPing;                        // 0xC8
    int nMissed;                            // 0xD0
};
struct PongHandler
{
    Connection* pConnection;                // 0x00

    void OnPong(const StringView& tData);
};

// A pong came in: when it isn't the answer to the last ping, that is logged, and the client is closed when it was the second in a row.
// 0x00000001413AADF0
void PongHandler::OnPong(const StringView& tData)
{
    if (!pConnection->pSettings->tCheckPongs.Get()->bValue)
        return;
    if (pConnection->nPing && tData.nSize == 8 && *(const long long*)tData.pData == pConnection->nPing)
    {
        pConnection->nMissed = 0;
        pConnection->nPing = 0;
        return;
    }
    const WeakClient& tWeak = pConnection->tClient;
    Counts_Weak* const pCounts = tWeak.pCounts;
    if (!pCounts || !pCounts->TryAdd())
        return;
    HeldClient tClient(tWeak.pObject, pCounts);
    if (tClient.pObject)
    {
        LOG_ERROR_Log << "WebSocket pong didnt match expected for " << sub_00000001413AA450(tClient.pObject) << " [" << Shown(pConnection->pSocket->tRemote) << "]";
        if (pConnection->nMissed == 1)
            tClient.pObject->Close();
    }
}
