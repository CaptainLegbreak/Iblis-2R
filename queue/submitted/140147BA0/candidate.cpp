struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern int g_0000000141DEBCF0;   // 0x0000000141DEBCF0
extern void* g_0000000141DEBD60;   // 0x0000000141DEBD60
// The ids of the closed panels, as a fixed stack.
struct IdStack_140147BA0
{
    unsigned short aIds[10];                // 0x00
    unsigned short nCount;                  // 0x14

    void Push(const unsigned short& nId)
    {
        if (nCount < 9)
        {
            aIds[nCount] = nId;
            ++nCount;
        }
    }
};
// The open menu's state; the closed panels' ids are part of it.
struct Menu_140147BA0
{
    bool bClosing;                          // 0x00
    int nState;                             // 0x04
    unsigned short nPanel;                  // 0x08
    unsigned short nNextPanel;              // 0x0A
    char pad0C[0x150 - 0x0C];
    IdStack_140147BA0 tClosed;              // 0x150
};
extern Menu_140147BA0 g_0000000141DEBC30;   // 0x0000000141DEBC30
// iblis: differs the state as one object: its first member is the flag the other units name
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
// iblis: differs its callers' view: the map, a value it never reads, and the value
struct Unit;
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is the old build's
inline Unit* GetUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
inline Unit* GetPanelUnit()
{
    return g_0000000141DEBCF0 ? GetUnit(g_0000000141DEBCEC, 1) : nullptr;
}
struct Packet_140147BA0
{
    unsigned char nId;                      // 0x00
    unsigned char nMode;                    // 0x01
    unsigned short nPanel;                  // 0x02
    int nNpcId;                             // 0x04
};

typedef void (*Callback_1401448C0)();
void NPCMENU_NpcTextCallback();   // 0x0000000140143F20
void sub_0000000140115DC0(void* pPanel, unsigned short nId, Callback_1401448C0 pfnCallback);   // 0x0000000140115DC0
void sub_000000014014DB10(int);   // 0x000000014014DB10
void sub_00000001400909B0(int, int);   // 0x00000001400909B0
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50

inline void SendPanel_140147BA0(int nNpcId, unsigned short nPanel)
{
    Packet_140147BA0 tPacket;
    tPacket.nId = 0x31;
    tPacket.nMode = 1;
    tPacket.nPanel = nPanel;
    tPacket.nNpcId = nNpcId;
    sub_0000000140120D50(&tPacket, sizeof(tPacket));
}

// Drops the pending buffer when 0x141DEBD60 is set; then, with no open panel, clears the state and calls
// 0x14014DB10 and 0x1400909B0(8, 0); otherwise closes the current panel (remembering up to nine ids), sets the
// closing flag unless the next id is 0xFFFF, and reports the current id through 0x140120D50.
// 0x0000000140147BA0
bool sub_0000000140147BA0(void* pUnused)
{
    if (g_0000000141DEBD60)
    {
        sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
        g_0000000141DEBE58 = nullptr;
        unsigned long long nValue = 0;
        sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
        g_0000000141DEBD60 = nullptr;
    }
    if (!GetPanelUnit())
    {
        g_0000000141DEBC30.nState = 0;
        sub_000000014014DB10(g_0000000141DEBCEC);
        sub_00000001400909B0(8, 0);
        return true;
    }
    unsigned short nId = g_0000000141DEBC30.nPanel;
    { auto t_2748 = GetPanelUnit(); sub_0000000140115DC0(t_2748, nId, NPCMENU_NpcTextCallback); }
    g_0000000141DEBC30.tClosed.Push(g_0000000141DEBC30.nPanel);
    if (g_0000000141DEBC30.nNextPanel == 0xFFFF)
    {
        g_0000000141DEBC30.nState = 0;
    }
    else
    {
        g_0000000141DEBC30.bClosing = true;
    }
    SendPanel_140147BA0(g_0000000141DEBCEC, g_0000000141DEBC30.nPanel);
    return true;
}
