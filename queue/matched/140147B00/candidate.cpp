struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern void* g_0000000141DEBD60;   // 0x0000000141DEBD60
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
extern unsigned short g_0000000141DEBC38;   // 0x0000000141DEBC38
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34

struct IdObjectMap_1400DD120;
struct Unread_14014ED20
{
    int nValue;
};
void sub_000000014014ED20(IdObjectMap_1400DD120& tMap, Unread_14014ED20 tUnread, const void* pSource);   // 0x000000014014ED20
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50
void sub_000000014014DB10(int); // 0x14014DB10
void sub_00000001400909B0(int, int); // 0x1400909B0

struct Packet_140147B00
{
    unsigned char nType;                    // 0x00
    unsigned char nMode;                    // 0x01
    unsigned short nValue;                  // 0x02
    int nId;                                // 0x04
};
static inline void SendPacket_140147B00(unsigned char nMode, unsigned short nValue, int nId)
{
    Packet_140147B00 tPacket;
    tPacket.nType = 0x31;
    tPacket.nMode = nMode;
    tPacket.nValue = nValue;
    tPacket.nId = nId;
    sub_0000000140120D50(&tPacket, sizeof(tPacket));
}

static inline void Select_140147B00(unsigned long long nValue)
{
    sub_000000014014ED20(*static_cast<IdObjectMap_1400DD120*>(g_0000000141E076B0), Unread_14014ED20{ 0 }, &nValue);
}

// Closes the open panel (frees its buffer, resets it and restores the previous selection), then clears the state.
// 0x0000000140147B00
bool sub_0000000140147B00(void* pUnused)
{
    if (g_0000000141DEBD60)
    {
        sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
        g_0000000141DEBE58 = nullptr;
        Select_140147B00(0);
        g_0000000141DEBD60 = nullptr;
        SendPacket_140147B00(1, g_0000000141DEBC38, g_0000000141DEBCEC);
    }
    g_0000000141DEBC34 = 0;
    sub_000000014014DB10(g_0000000141DEBCEC);
    sub_00000001400909B0(8, 0);
    return true;
}
