#include "D2Assert.h"

typedef unsigned char uint8_t;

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
void sub_000000014006E4A0(char* pTarget, const void* pEvent);   // 0x000000014006E4A0

class Handler_14006E4A0
{
public:
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(const void* pEvent);
};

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

// 0x14006E4A0's body, inlined for the first list.
inline void Notify(char* pTarget, const void* pEvent)
{
    if (!*(const char*)sub_0000000140244490())
        return;
    ListenerList_14006E4A0* pList = (ListenerList_14006E4A0*)pTarget;
    for (Listener_14006E4A0* pListener = pList->pData; pListener != pList->pData + pList->nCount; ++pListener)
    {
        Listener_14006E4A0 tListener(*pListener);
        tListener(pEvent);
    }
}

struct Record_1401B7560
{
    char pad000[0x170];
    int nPassiveCalc;                       // 0x170
    char pad174[0x1A0 - 0x174];
    int nChargeCalc;                        // 0x1A0
    char pad1A4[0x2EC - 0x1A4];
};
struct Object_1401B5340
{
    char pad000[0x28];
    unsigned int nLowSeed;                  // 0x028
    unsigned int nHighSeed;                 // 0x02C
    char pad030[0x1BD - 0x30];
    uint8_t nType;                       // 0x1BD
};
Record_1401B7560* sub_0000000140067390(uint8_t nType, int nId);   // 0x0000000140067390
int sub_000000014028F730(Object_1401B5340* pUnit);   // 0x000000014028F730
int sub_000000014028D240(uint8_t nType, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x000000014028D240
int sub_000000014018D3F0(Object_1401B5340* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014018D3F0

__forceinline uint8_t UNITS_GetVersion(const Object_1401B5340* pUnit) { if (!pUnit) return 0; return pUnit->nType; }

struct ChargeEvent
{
    Object_1401B5340* pUnit;                // 0x00
    int nCharges;                           // 0x08
};
struct SkillEvent
{
    Object_1401B5340* pUnit;                // 0x00
    int nSkillId;                           // 0x08
    int nRoll;                              // 0x0C
    int n10;                                // 0x10
    bool b14;                               // 0x14
};
template <class T> inline const T& Clamp(const T& v, const T& lo, const T& hi) { return v < lo ? lo : v > hi ? hi : v; }

// Tells the listeners how many charges the unit's skill has left, then that the skill is used, and starts it.
// 0x00000001401BDE10
int sub_00000001401BDE10(Object_1401B5340* pUnit, int nSkillId, int nSkillLevel)
{
    const uint8_t nType = UNITS_GetVersion(pUnit);
    Record_1401B7560* pSkillsTxtRecord = sub_0000000140067390(nType, nSkillId);
    if (pSkillsTxtRecord)
    {
        const int nCount = sub_000000014028F730(pUnit) ? 0 : sub_000000014028D240(nType, pUnit, pSkillsTxtRecord->nChargeCalc, nSkillId, nSkillLevel);
        if (nCount > 0)
        {
            const int nMax = sub_000000014028D240(nType, pUnit, pSkillsTxtRecord->nPassiveCalc, nSkillId, nSkillLevel);
            const int nCharges = Clamp(nCount - 1, 0, nMax);
            ChargeEvent tEvent;
            tEvent.pUnit = pUnit;
            tEvent.nCharges = nCharges;
            Notify((char*)sub_0000000140244490() + 0x2E8, &tEvent);
        }
    }
    {
        SkillEvent tEvent;
        tEvent.n10 = -1;
        tEvent.pUnit = pUnit;
        tEvent.nSkillId = nSkillId;
        D2_ASSERT(pUnit);
        const unsigned long long nSeed = pUnit->nLowSeed * 0x6AC690C5ull + pUnit->nHighSeed;
        tEvent.b14 = true;
        pUnit->nLowSeed = (unsigned int)nSeed;
        pUnit->nHighSeed = (unsigned int)(nSeed >> 32);
        tEvent.nRoll = (unsigned int)nSeed & 1;
        sub_000000014006E4A0((char*)sub_0000000140244490() + 0x288, &tEvent);
    }
    return sub_000000014018D3F0(pUnit, nSkillId, nSkillLevel);
}
