#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1402EB300
{
    char unk0x00[0x24];
    int nValue1;                            // 0x24
    int nValue2;                            // 0x28
    char unk0x2C[0x10];
    int nRollRange;                         // 0x3C
    char unk0x40[0x16C];
};

struct D2DataTablesStrc
{
    char unk0x00[0x14D8];
    Record_1402EB300* pRecords_14D8;        // 0x14D8
    unsigned long long nRecords_14D8;       // 0x14E0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

struct Seed_1402EB300
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

inline unsigned int SEED_RollRandomNumber(Seed_1402EB300* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}

inline int SEED_RollLimitedRandomNumber(Seed_1402EB300* pSeed, int nMax)
{
    if (nMax > 0)
    {
        if ((nMax - 1) & nMax)
            return SEED_RollRandomNumber(pSeed) % (unsigned int)nMax;
        return SEED_RollRandomNumber(pSeed) & (nMax - 1);
    }
    return 0;
}

inline Record_1402EB300* GetRecord_1402EB300(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_0000000141E14C40[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_14D8)
            return &pDataTables->pRecords_14D8[nId];
    }
    return nullptr;
}

struct Allocator_1402EB300
{
    virtual void Slot00();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
void sub_00000001407D0100();   // 0x00000001407D0100
extern char g_0000000141D0B100[];   // 0x0000000141D0B100
extern volatile long long g_0000000141E15570;   // 0x0000000141E15570

struct Links_1402EB300
{
    void* pFirst;                           // 0x48
    void* pSecond;                          // 0x50
    Links_1402EB300() : pFirst(nullptr), pSecond(nullptr) {}
};

struct Event_1402EB300
{
    int nRecordId;                          // 0x00
    int nRoll;                              // 0x04
    Record_1402EB300* pRecord;              // 0x08
    char unk0x10[0x08];
    int nValueA1;                           // 0x18
    int nValueA2;                           // 0x1C
    int nValueB1;                           // 0x20
    int nValueB2;                           // 0x24
    char unk0x28[0x20];
    Links_1402EB300 tLinks;                 // 0x48
    char unk0x58[0x08];
    int nState;                             // 0x60
    char unk0x64[0x24];
    Event_1402EB300* pNext;                 // 0x88
    long long nSerial;                      // 0x90
};

struct Values_1402EB300
{
    int nA1;                                // 0x00
    int nA2;                                // 0x04
    int nB1;                                // 0x08
    int nB2;                                // 0x0C
};

struct Owner_1402EB300
{
    char unk0x00[0x1C0];
    Event_1402EB300* pEvents;               // 0x1C0
};

#include <new>
extern "C" long long _InterlockedIncrement64(long long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement64)

// 0x00000001402EB300
Event_1402EB300* sub_00000001402EB300(uint8_t nVersion, Owner_1402EB300* pOwner, int nRecordId, const Values_1402EB300* pValues, Seed_1402EB300* pSeed)
{
    sub_00000001407D0100();
    Event_1402EB300* pEvent = new (reinterpret_cast<Allocator_1402EB300*>(g_0000000141D0B100)->Alloc(sizeof(Event_1402EB300), 16)) Event_1402EB300();
    Record_1402EB300* pRecord = GetRecord_1402EB300(nVersion, nRecordId);
    pEvent->pRecord = pRecord;
    pEvent->nRecordId = nRecordId;
    pEvent->nRoll = SEED_RollLimitedRandomNumber(pSeed, pEvent->pRecord->nRollRange);
    pEvent->nValueA1 = pValues->nA1;
    pEvent->nValueA2 = pValues->nA2;
    pEvent->nSerial = _InterlockedIncrement64(&g_0000000141E15570);
    if (pEvent->pRecord->nValue1 && pEvent->pRecord->nValue2)
    {
        pEvent->nValueB1 = pEvent->pRecord->nValue1;
        pEvent->nValueB2 = pEvent->pRecord->nValue2;
    }
    else
    {
        pEvent->nValueB1 = pValues->nB1;
        pEvent->nValueB2 = pValues->nB2;
    }
    pEvent->nState = 1;
    pEvent->pNext = pOwner->pEvents;
    pOwner->pEvents = pEvent;
    return pEvent;
}
