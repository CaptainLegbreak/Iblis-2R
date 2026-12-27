struct Storage_14006E5A0
{
    unsigned long long aWords[5];

    Storage_14006E5A0(Storage_14006E5A0& other);
};
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

inline Storage_14006E5A0::Storage_14006E5A0(Storage_14006E5A0& other)
{
    aWords[0] = 1;
    sub_000000014006E5A0(this, &other);
}
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Registry_140244490;
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490

// The handler held in a listener's storage: slot 0 destroys it, slot 1 calls it with the event.
class Handler_14006E4A0
{
public:
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(const void* pEvent);
};

// A listener: its handler, then a word kept with it.
struct Listener_14006E4A0
{
    Storage_14006E5A0 tHandler;             // 0x00
    unsigned long long n28;                 // 0x28

    Listener_14006E4A0(Listener_14006E4A0& other) : tHandler(other.tHandler), n28(other.n28)
    {
    }

    ~Listener_14006E4A0()
    {
        Handler_14006E4A0* pHandler = (*(const unsigned char*)&tHandler & 1)
            ? (Handler_14006E4A0*)(tHandler.aWords[0] & ~1ULL) : (Handler_14006E4A0*)&tHandler;
        if (pHandler)
        {
            pHandler->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)&tHandler);
        }
    }

    Handler_14006E4A0* Get()
    {
        return (*(const unsigned char*)&tHandler & 1)
            ? (Handler_14006E4A0*)(tHandler.aWords[0] & ~1ULL) : (Handler_14006E4A0*)&tHandler;
    }

    void operator()(const void* pEvent)
    {
        if (Get())
            Get()->Invoke(pEvent);
    }
};

struct ListenerList_14006E4A0
{
    Listener_14006E4A0* pData;              // 0x00
    unsigned long long nCount;              // 0x08
};

struct Unit;
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
struct Unit
{
    int nType;                              // 0x00
    int nClassId;                           // 0x04
    int id;                                 // 0x08
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
struct Manager_C84210
{
    char unk0x0000[0x4590];
    int n4590;                              // 0x4590
    int n4594;                              // 0x4594
};
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0
struct BitReader_1400E1060
{
    const void* pData;          // 0x00
    long long nBitCount;        // 0x08
    long long nBitPos;          // 0x10
    long long nCache;           // 0x18
    int nCacheBits;             // 0x20
};
unsigned int sub_000000014075C540(BitReader_1400E1060* pReader, int nBits);   // 0x000000014075C540
inline void InitReader(BitReader_1400E1060* pReader, const void* pData, long long nBytes)
{
    pReader->pData = pData;
    pReader->nBitCount = nBytes * 8;
    pReader->nBitPos = 0;
    pReader->nCache = 0;
    pReader->nCacheBits = 0;
}
inline int ReadSigned(BitReader_1400E1060* pReader, int nBits)
{
    int nValue = sub_000000014075C540(pReader, nBits);
    if (nBits < 32 && (nValue & (1 << (nBits - 1))))
        nValue |= ((1 << nBits) - 1) ^ 0xFFFFFFFF;
    return nValue;
}
#pragma pack(push, 1)
struct Packet_1400E6AA0
{
    unsigned char nHeader;                  // 0x00
    int nAttackerId;                        // 0x01
    int nTargetId;                          // 0x05
    unsigned char nTypes;                   // 0x09
    unsigned char nLife;                    // 0x0A
    unsigned char nFlags;                   // 0x0B
};
#pragma pack(pop)
struct Event_1400E6AA0
{
    Unit* pAttacker;                        // 0x00
    Unit* pTarget;                          // 0x08
    bool b10;                               // 0x10
    bool b11;                               // 0x11
    float fLife;                            // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
};
struct Registry_140244490
{
    bool bEnabled;
    char unk0x001[0x248 - 1];
    ListenerList_14006E4A0 tList248;        // 0x248
};
inline Unit* FindUnit(int nId, int nType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nType], nId & 0x7F, nId, nType);
}
inline void SetLastAttacker(int nId, int nType)
{
    sub_0000000140C088E0()->n4590 = nId;
    sub_0000000140C088E0()->n4594 = nType;
}
inline void Notify(ListenerList_14006E4A0* pList, const void* pEvent)
{
    if (!*(const char*)sub_0000000140244490())
        return;
    for (Listener_14006E4A0* pListener = pList->pData; pListener != pList->pData + pList->nCount; ++pListener)
    {
        Listener_14006E4A0 tListener(*pListener);
        tListener(pEvent);
    }
}

// The packet of a hit: keeps who hit the player last and tells the listeners.
// 0x00000001400E6AA0
void sub_00000001400E6AA0(Packet_1400E6AA0* pPacket)
{
    int nAttackerType, nTargetType, n10, n11;
    {
        BitReader_1400E1060 tReader;
        InitReader(&tReader, &pPacket->nTypes, 1);
        nAttackerType = ReadSigned(&tReader, 3);
        nTargetType = ReadSigned(&tReader, 3);
        n10 = ReadSigned(&tReader, 1);
        n11 = ReadSigned(&tReader, 1);
    }
    Unit* pAttacker = FindUnit(pPacket->nAttackerId, nAttackerType);
    Unit* pTarget = FindUnit(pPacket->nTargetId, nTargetType);
    float fLife = (float)pPacket->nLife / 255.0f;
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pAttacker && pTarget && pPlayer && pPlayer == pTarget && !pTarget->nType && pAttacker != pPlayer)
        SetLastAttacker(pAttacker->id, pAttacker->nType);
    Event_1400E6AA0 tEvent;
    tEvent.pAttacker = pAttacker;
    tEvent.pTarget = pTarget;
    tEvent.b10 = n10 != 0;
    tEvent.b11 = n11 != 0;
    tEvent.fLife = fLife;
    tEvent.n18 = pPacket->nFlags & 0xF;
    tEvent.n1C = pPacket->nFlags & 0xF0;
    Notify(&sub_0000000140244490()->tList248, &tEvent);
}
