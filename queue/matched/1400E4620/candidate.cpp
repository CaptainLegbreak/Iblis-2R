// 0x00000001400E4620

#pragma pack(push, 1)
struct Packet_1400E4620
{
    unsigned char nHeader;   // 0x00
    bool bForward;   // 0x01
    unsigned char b2;   // 0x02
    unsigned short w3;   // 0x03
    int n5;   // 0x05
    unsigned int dwUnitId;   // 0x09
};
#pragma pack(pop)

struct sub_0000000140C6D100_Link
{
    char _unk0x00[0x4];
    int nType;
    unsigned int dwUnitId;
    unsigned int dwOwnerId;
    char _unk0x10[0x10];
    int nState;
    char _unk0x24[0xC];
    sub_0000000140C6D100_Link* pNext;
};

struct Unit
{
    char _unk0x00[0x8];
    unsigned int id;   // 0x08
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

void sub_00000001400F5830(unsigned int dwUnitId, int n5, int b2, unsigned short w3);   // 0x00000001400F5830
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0

// Forwards the packet when its flag is set; otherwise removes the unit's link from the list,
// unless it is the type-7 link owned by the local player, which is only marked.
// 0x00000001400E4620
void sub_00000001400E4620(Packet_1400E4620* pPacket)
{
    unsigned int dwUnitId = pPacket->dwUnitId;
    if (pPacket->bForward)
    {
        sub_00000001400F5830(dwUnitId, pPacket->n5, pPacket->b2, pPacket->w3);
        return;
    }
    sub_0000000140C6D100_Link* pPrev = nullptr;
    for (sub_0000000140C6D100_Link* p = g_0000000141DEAAD0; p; pPrev = p, p = p->pNext)
    {
        if (p->dwUnitId != dwUnitId)
            continue;
        if (p->nType == 7)
        {
            Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
            unsigned int dwOwnerId = pPlayer == nullptr ? 0xFFFFFFFF : pPlayer->id;
            if (p->dwOwnerId == dwOwnerId)
            {
                p->nState = 1;
                return;
            }
        }
        if (pPrev)
            pPrev->pNext = p->pNext;
        else
            g_0000000141DEAAD0 = p->pNext;
        sub_0000000140B3AC60()->Free(p);
        return;
    }
}
