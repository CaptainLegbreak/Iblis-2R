struct Unit
{
    int nType;                          // 0x00
    char pad04[0x08];
    int mode;                         // 0x0C
    char pad10[0x114];
    unsigned int flags;                // 0x124
    unsigned int secondaryFlags;              // 0x128
};

struct Options_14008FC90
{
    unsigned short nUnknown0 : 2;
    unsigned short bEnabled : 1;
    unsigned short bHardcoreDeath : 1;
    unsigned short nUnknown4 : 12;
};
extern unsigned short g_0000000141C7874C;   // 0x0000000141C7874C
// Whether option bit 2 is set.
inline bool IsOptionEnabled() { return static_cast<unsigned char>(reinterpret_cast<const Options_14008FC90*>(&g_0000000141C7874C)->bEnabled); }

struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct Event_140138E00
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140138E00* pEvent);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
inline void Send(Event_140138E00* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
}
// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_140138E00(const char* szEvent, const char* szPanel, unsigned long long nSize)
{
    Event_140138E00 tEvent;
    auto nEvent = HashName(szEvent);
    auto nManager = HashName("PanelManager");
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szPanel, nSize);
    tEvent.bOwned = true;
    Send(&tEvent);
}

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C79061;   // 0x0000000141C79061
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
struct Object_140114C80;
extern Object_140114C80* g_0000000141DEAAD8;   // 0x0000000141DEAAD8
extern int g_0000000141C79064;   // 0x0000000141C79064
extern int g_0000000141C7906C;   // 0x0000000141C7906C
extern int g_00000001418E5104;   // 0x00000001418E5104
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern int g_0000000141DEBCF0;   // 0x0000000141DEBCF0
extern const int* const g_00000001415691D0[32];   // 0x00000001415691D0
void sub_0000000140B89FC0();   // 0x0000000140B89FC0
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
void sub_0000000140B87E20(bool bEnable);   // 0x0000000140B87E20
void sub_0000000140120330();   // 0x0000000140120330
void sub_000000014006C770(Unit* pUnit);   // 0x000000014006C770
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50
void sub_000000014014DB10(int);   // 0x000000014014DB10
void sub_00000001400909B0(int nPanel, int nMode);   // 0x00000001400909B0

inline bool IsDead_14008FC90(Unit* pUnit)
{
    if (pUnit->flags & 0x10000)
        return true;
    switch (pUnit->nType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 0x11;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 0xC;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

// 0x0000000140075450
inline void sub_0000000140075450()
{
    sub_0000000140B89FC0();
    g_0000000141C79061 = 1;
    Unit* pUnit = sub_000000014006B290(g_PlayerIndex);
    if (!pUnit)
        return;
    sub_0000000140B87E20(IsDead_14008FC90(pUnit) && IsOptionEnabled());
}

// Whether a panel may change: the menu key of a dead hero closes the death message, and panels that rule each other out
// are closed first.
// 0x000000014008FC90
bool sub_000000014008FC90(int nPanel, int nMode, bool bApply)
{
    if (nMode == 0 || (nMode == 2 && !g_0000000141DDF000[nPanel]))
    {
        if (nPanel == 5 || nPanel == 9)
        {
            if (g_0000000141DEBE58 && nPanel == 5)
            {
                if (!g_0000000141DDF000[23])
                    return false;
            }
            else if (nPanel == 9)
            {
                Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
                if (!pPlayer)
                    return false;
                if (pPlayer->nType == 0 && pPlayer->mode == 0x11)
                {
                    if (!bApply)
                        return false;
                    PanelEvent_140138E00("ClosePanel", "YouDiedModal", sizeof("YouDiedModal"));
                    Options_14008FC90* pOptions = reinterpret_cast<Options_14008FC90*>(&g_0000000141C7874C);
                    if (pOptions->bEnabled)
                    {
                        sub_0000000140120330();
                        pOptions->bHardcoreDeath = 1;
                        g_0000000141C79064 = 0;
                        g_0000000141C7906C = 0;
                        g_00000001418E5104 = 0;
                        sub_0000000140075450();
                    }
                    else
                    {
                        sub_000000014006C770(pPlayer);
                        unsigned char nPacket = 0x3F;
                        sub_0000000140120D50(&nPacket, 1);
                    }
                    return false;
                }
            }
        }
        if (g_0000000141DEAAD8 && nPanel != 6 && nPanel != 7 && nPanel != 10 && nPanel != 16 && nPanel != 18)
            return false;
        for (unsigned int i = 0; i < 32; ++i)
        {
            if (!g_0000000141DDF000[i])
                continue;
            switch (g_00000001415691D0[i][nPanel])
            {
            case 0:
                break;
            case 1:
                if (bApply)
                    sub_00000001400909B0(i, 0);
                break;
            case 4:
                if (bApply && g_0000000141DEBCF0)
                    sub_000000014014DB10(g_0000000141DEBCEC);
                break;
            case 2:
            case 3:
            default:
                return false;
            }
        }
    }
    return true;
}
