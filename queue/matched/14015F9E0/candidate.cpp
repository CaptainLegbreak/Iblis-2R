struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct D2UnitStrc;
extern int g_PlayerIndex;   // 0x0000000141DD2314
D2UnitStrc* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
void UNITSND_PlayPlayerSpeech(D2UnitStrc* pUnit, unsigned short nEvent);   // 0x000000014011E210
// iblis: differs the call here passes the event as a 16-bit number (movzx edx, bx)
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
struct IdObjectMap_1400DD120;
void sub_00000001400DCEF0(IdObjectMap_1400DD120& tMap, unsigned long long nKey, const void* pSource);   // 0x00000001400DCEF0
struct Item_14015F9E0;
struct Items_14015FAD0
{
    Item_14015F9E0* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Items_14015FAD0() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    ~Items_14015FAD0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct TheirItems_14015FAD0
{
    Item_14015F9E0* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    TheirItems_14015FAD0() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    ~TheirItems_14015FAD0()
    {
        if (!bNotOwned)
        {
            sub_0000000140B3AC60()->Free(pData);
        }
    }
};
bool sub_000000014015CE80(Items_14015FAD0* pItems);   // 0x000000014015CE80
void sub_000000014015D040(TheirItems_14015FAD0* pItems);   // 0x000000014015D040
bool sub_000000014015BD50(Items_14015FAD0* pOurs, TheirItems_14015FAD0* pTheirs);   // 0x000000014015BD50
bool sub_000000014015B990();   // 0x000000014015B990

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slot
struct Param_14015F9E0 { int nValue; };

// Agrees to the trade: the player says so when there is no room, else the items are swapped or the trade is called off.
// 0x000000014015F9E0
void sub_000000014015F9E0(Param_14015F9E0 tParam)
{
    int nValue = tParam.nValue;
    (void)nValue;
    Items_14015FAD0 tOurs;
    if (!sub_000000014015CE80(&tOurs))
    {
        const unsigned short nEvent = 0x18;
        UNITSND_PlayPlayerSpeech(sub_000000014006B290(g_PlayerIndex), nEvent);
        bool bReady = false;
        sub_00000001400DCEF0(*static_cast<IdObjectMap_1400DD120*>(g_0000000141E076B0), 0x69d7b777a08f2e84ull, &bReady);
        return;
    }
    TheirItems_14015FAD0 tTheirs;
    sub_000000014015D040(&tTheirs);
    if (!sub_000000014015BD50(&tOurs, &tTheirs))
        sub_000000014015B990();
}
