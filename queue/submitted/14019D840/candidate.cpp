// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_1400932B0
{

struct Flag_1400932B0
{
    char unk0x00[0x10];
    unsigned char* pValue;                      // 0x10
};

struct Node_1400932B0
{
    Node_1400932B0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_1400932B0* pEntry;                     // 0x10
};

struct Map_1400932B0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400932B0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400932B0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400932B0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400932B0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Looks the key up in the hash map and returns the byte its entry points at, or 0 when absent.
// 0x00000001400932B0
static __declspec(noinline) unsigned char sub_00000001400932B0(const Map_1400932B0* pMap, unsigned long long nKey)
{
    Node_1400932B0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}

template<class A0, class A1> __forceinline unsigned char Call(A0&& a0, A1&& a1)
{
    return sub_00000001400932B0((const Map_1400932B0*)a0, (unsigned long long)a1);
}
}
struct Widget;
struct Unit;
extern bool g_0000000141DDF016;   // 0x0000000141DDF016
struct Map_1400932B0;
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
static __forceinline unsigned char Ask_sub_00000001400932B0(const Map_1400932B0* a0, unsigned long long a1) { return (unsigned char)::Known_1400932B0::Call(a0, a1); }
void sub_00000001405F7FA0(Widget* panel, void* event);   // 0x00000001405F7FA0
void sub_000000014019E490(Widget* pPanel, void* pEvent);   // 0x000000014019E490
void sub_000000014019E320(Widget*, Unit*);   // 0x000000014019E320
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
bool sub_000000014015BF20();   // 0x000000014015BF20
void sub_000000014015C570();   // 0x000000014015C570
void sub_00000001400909B0(int, int);   // 0x00000001400909B0
struct IdObjectMap_1400DD120;
// The key, which the function has built in and does not read.
struct Unread_14019EF40
{
    unsigned long long n;
};
void sub_000000014019EF40(IdObjectMap_1400DD120& tMap, Unread_14019EF40 tUnread, const void* pSource);   // 0x000000014019EF40
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Message_14019D840
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    void* pData;                            // 0x10
    bool bText;                             // 0x18

    __forceinline Message_14019D840(unsigned long long nTo, unsigned long long nWhat) 
    {
        pData = nullptr;
        bText = true;
        nTarget = nTo;
        nAction = nWhat;
    }
    __forceinline ~Message_14019D840()
    {
        if (pData)
        {
            using FreeFn = void (*)(void*, void*);
            void*** const pAllocator = reinterpret_cast<void***>(reinterpret_cast<char*>(&g_0000000141998D18));
            reinterpret_cast<FreeFn>((*pAllocator)[4])(pAllocator, pData);
        }
    }
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Broadcast(Message_14019D840* pMessage);
    char pad008[0xB0];
    bool bChanged;                          // 0x0B8
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Event_14019D840
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
};
struct Panel_14019D840
{
    char pad000[0x168];
    char tGold[8];                          // 0x168
};

inline bool IsGamepadMode() { return Ask_sub_00000001400932B0(static_cast<const Map_1400932B0*>(g_0000000141E076B0), 0x58A6C9ACC4942E9Cull) != 0; }

inline void OnPanelMessage(Panel_14019D840* pPanel, const Event_14019D840* pEvent)
{
    switch (pEvent->nAction)
    {
    case 0x347909E3C8D1DC32ull:
    {
        sub_000000014019EF40(*(IdObjectMap_1400DD120*)g_0000000141E076B0, Unread_14019EF40{ 0x918FED1164DE6C2Dull }, pPanel->tGold);
        const unsigned long long nAction = sub_000000014005FAB0("penPanel", 0xAF64024C86022D1Eull);
        const unsigned long long nTarget = sub_000000014005FAB0("anelManager", 0xAF640D4C86023FCFull);
        Message_14019D840 tMessage(nTarget, nAction);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tMessage), "DropGoldModal", 14);
        tMessage.bText = true;
        if (g_0000000141E076A8)
            g_0000000141E076A8->Broadcast(&tMessage);
        return;
    }
    case 0x5E8250FB85D64C23ull:
        if (IsGamepadMode())
        {
            if (!sub_000000014015BF20())
                sub_000000014015C570();
        }
        else
        {
            sub_00000001400909B0(1, 0);
        }
        if (g_0000000141E076A8)
            g_0000000141E076A8->bChanged = true;
        return;
    case 0xCEB2CC255C18D304ull:
        sub_000000014019E320(reinterpret_cast<Widget*>(pPanel), sub_000000014006B290(g_PlayerIndex));
        return;
    }
}

// What the player's inventory panel does with a message: its own, the ones for the grid, and the rest as any panel does.
// 0x000000014019D840
void sub_000000014019D840(Panel_14019D840* pPanel, Event_14019D840* pEvent)
{
    if (g_0000000141DDF016 && !IsGamepadMode())
        return;
    switch (pEvent->nTarget)
    {
    case 0x55B15539D028679ull:
        OnPanelMessage(pPanel, pEvent);
        return;
    case 0x4AE067C6248B6042ull:
        sub_000000014019E490(reinterpret_cast<Widget*>(pPanel), pEvent);
        return;
    default:
        sub_00000001405F7FA0(reinterpret_cast<Widget*>(pPanel), pEvent);
    }
}
