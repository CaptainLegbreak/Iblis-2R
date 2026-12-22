struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct UI
{
    char aUnknown000[0xD8];
    bool bD8;                               // 0xD8
};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
struct D2LevelStrc
{
    char aUnknown00[0x20];
    unsigned char nAct;                     // 0x20
};
struct D2ActiveRoomStrc
{
    char aUnknown00[0x48];
    D2LevelStrc* dirty;                     // 0x48
};
struct D2UnitStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char sub_0000000140082F30();   // 0x0000000140082F30
// iblis: differs the difficulty, 0 to 2

struct Values_1400646E0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    Values_1400646E0() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Values_1400646E0()
    {
        if (nCapacity >= 0)
            sub_0000000140BB4BD0()->Free(pData);
    }
};

struct Presence_1400646E0
{
    int nCode;                              // 0x00
    int nValue;                             // 0x04
    Values_1400646E0 tValues;               // 0x08

    Presence_1400646E0(int nNewCode, int nNewValue) : nCode(nNewCode), nValue(nNewValue) {}
};
__declspec(noalias) void sub_0000000140C0DA10(void* pPresence, const Presence_1400646E0& tValue);   // 0x0000000140C0DA10

struct Event_1400646E0
{
    virtual void Slot0();
    virtual bool IsHandled();               // 0x08
};

inline int GetAct_1400646E0()
{
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (pPlayer)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom((D2UnitStrc*)pPlayer);
        if (pRoom && pRoom->dirty)
            return pRoom->dirty->nAct;
    }
    return 0;
}

inline int GetStage_1400646E0()
{
    int nStage = 1;
    if (g_0000000141EF6910 && !g_0000000141EF6910->bD8)
    {
        nStage = GetAct_1400646E0() + 2;
        switch (sub_0000000140082F30())
        {
        case 1:
            nStage += 5;
            break;
        case 2:
            nStage += 10;
            break;
        }
    }
    return nStage;
}

inline void PostValue_1400646E0(int nCode, int nValue)
{
    Presence_1400646E0 tPresence(nCode, nValue);
    sub_0000000140C0DA10((char*)sub_0000000140C062C0() + 0x5089B0, tPresence);
}

// Posts how far the player is: 1 outside a game, else the act and the difficulty in one number.
// 0x00000001400646E0
void sub_00000001400646E0(void* pUnused, Event_1400646E0* pEvent)
{
    if (pEvent->IsHandled())
        return;
    const int nStage = GetStage_1400646E0();
    PostValue_1400646E0('root', nStage);
}
