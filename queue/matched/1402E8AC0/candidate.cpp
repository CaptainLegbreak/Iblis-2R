#include <new>

extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
void* memset(void*, int, size_t);   // 0x00000001414E2C00

struct IAllocator_415AEB00
{
    virtual void Slot00();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pMemory);       // 0x20
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
typedef void (*GetSystemTimeProc)(D2FileTimeStrc* pTime);
extern GetSystemTimeProc g_0000000141C2D868;   // 0x0000000141C2D868

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    char unk0x10[0x18];                     // 0x10

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& operator=(const String_1400357E0& t) { return assign(t.pData, t.nSize); }
};
template <class T> struct Array_1402E8AC0
{
    T* pData;                               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    void clear() { nCount = 0; }
};
struct IdList_1402EA5D0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    IdList_1402EA5D0& operator=(const IdList_1402EA5D0& t);   // 0x00000001402EA5D0
};
struct EntryList_1402EA340
{
    char unk0x000[0x130];

    EntryList_1402EA340& operator=(const EntryList_1402EA340& t);   // 0x00000001402EA340
};
struct Account_1402E8AC0
{
    bool bValid;                            // 0x00
    IdList_1402EA5D0 tIds;                  // 0x08
    String_1400357E0 sFirst;                // 0x20
    String_1400357E0 sSecond;               // 0x48
    String_1400357E0 sThird;                // 0x70
};
struct ClientInfo_1402E8AC0
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
    void* p10;                              // 0x10
    unsigned char n18;                      // 0x18
    void* p20;                              // 0x20
    char unk0x28[8];
    int n30;                                // 0x30
    String_1400357E0 sName;                 // 0x38
    Account_1402E8AC0 tAccount;             // 0x60
    EntryList_1402EA340 tEntries;           // 0xF8
};
struct ClientSlot
{
    short nId;                              // 0x00
    unsigned int nValue;                             // 0x04
};
struct ClientQueue
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    unsigned int n08;                       // 0x08
    char unk0x0C[4];
    int n10;                                // 0x10
    int n14;                                // 0x14
    Array_1402E8AC0<int> a18;               // 0x18
    Array_1402E8AC0<int> a30;               // 0x30
    Array_1402E8AC0<int> a48;               // 0x48
    Array_1402E8AC0<int> a60;               // 0x60

    void Reset()
    {
        n00 = 0;
        n04 = 0;
        n08 = 0xFFFFFFFF;
        n10 = 0;
        n14 = 0;
        a18.clear();
        a30.clear();
        a48.clear();
        a60.clear();
    }
};
struct D2GameStrc;
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    char unk0x004[0x10 - 0x04];
    void* p10;                              // 0x010
    void* p18;                              // 0x018
    void* p20;                              // 0x020
    int n28;                                // 0x028
    char unk0x2C[0x84 - 0x2C];
    int n84;                                // 0x084
    int n88;                                // 0x088
    String_1400357E0 sName;                 // 0x090
    Account_1402E8AC0 tAccount;             // 0x0B8
    EntryList_1402EA340 tEntries;           // 0x150
    char unk0x280[0x2B0 - 0x280];
    D2GameStrc* pGame;                      // 0x2B0
    char unk0x2B8[0x4E8 - 0x2B8];
    unsigned long long nTimeout;            // 0x4E8
    ClientSlot HotkeySkills[16];                  // 0x4F0
    char unk0x570[0x5A0 - 0x570];
    long long nJoinTime;                    // 0x5A0
    char unk0x5A8[0x628 - 0x5A8];
    D2ClientStrc* pListNext;                    // 0x628
    D2ClientStrc* pNextInTable;             // 0x630
    char unk0x638[0x698 - 0x638];
    int aCounts[6];                         // 0x698
    unsigned char nItemFormat;              // 0x6B0
    ClientQueue tTrade;                     // 0x6B8
    char unk0x730[0x9E8 - 0x730];

    D2ClientStrc();   // 0x00000001402EAAF0
};
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemFormat;              // 0x106
    char unk0x107[0x138 - 0x107];
    D2ClientStrc* pClientList;              // 0x138
    int nClients;                           // 0x140
};
// static: the link knew that nothing hands out its address
static D2ClientStrc* g_0000000141DEE980[256];   // 0x0000000141DEE980
// iblis: differs the table of clients by the low byte of their id, seen as the clients it holds

inline D2ClientStrc* CLIENTS_Allocate()
{
    sub_000000014075F1C0();
    void* pMemory = reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Allocate(sizeof(D2ClientStrc), 0x10);
    memset(pMemory, 0, sizeof(D2ClientStrc));
    return new (pMemory) D2ClientStrc;
}

inline long long GetSystemTimeNanoseconds()
{
    D2FileTimeStrc tTime;
    g_0000000141C2D868(&tTime);
    union
    {
        struct
        {
            unsigned int nLow;
            unsigned int nHigh;
        };
        long long n;
    } t;
    t.nHigh = tTime.dwHighDateTime;
    t.nLow = tTime.dwLowDateTime;
    long long nTime = 0;
    const long long nTicks = t.n - 116444736000000000ll;
    for (int i = 0; i < 1; ++i)
        nTime += nTicks * 100;
    return nTime;
}

// Makes the server's record of a client that joins, from what is known of its account, and puts it on the game's list and
// in the table by id.
// 0x00000001402E8AC0
D2ClientStrc* sub_00000001402E8AC0(D2GameStrc* pGame, int nClientId, const ClientInfo_1402E8AC0* pInfo)
{
    D2ClientStrc* pClient = CLIENTS_Allocate();
    if (!pClient)
        return nullptr;
    pClient->nClientId = nClientId;
    pClient->nTimeout = GetTickCount64() + 180000;
    pClient->pGame = pGame;
    pClient->p10 = pInfo->p20;
    pClient->p18 = pInfo->p00;
    pClient->n28 = pInfo->n08;
    pClient->p20 = pInfo->p10;
    pClient->n84 = pInfo->n18;
    pClient->n88 = pInfo->n30;
    pClient->sName = pInfo->sName;
    pClient->tAccount = pInfo->tAccount;
    pClient->tEntries = pInfo->tEntries;
    pClient->nJoinTime = GetSystemTimeNanoseconds();
    pClient->tTrade.Reset();
    for (ClientSlot& tSlot : pClient->HotkeySkills)
    {
        tSlot.nId = -1;
        tSlot.nValue = -1;
    }
    for (int& nCount : pClient->aCounts)
        nCount = 0;
    pClient->pListNext = pGame->pClientList;
    pGame->pClientList = pClient;
    const int nTable = nClientId & 0xFF;
    pClient->pNextInTable = g_0000000141DEE980[nTable];
    g_0000000141DEE980[nTable] = pClient;
    pClient->nItemFormat = pGame->nItemFormat;
    ++pGame->nClients;
    return pClient;
}
