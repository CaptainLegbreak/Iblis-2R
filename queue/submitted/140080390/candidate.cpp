#include "D2Assert.h"
extern unsigned char g_0000000141D6826D;   // 0x0000000141D6826D
extern int g_0000000141D68240;   // 0x0000000141D68240
int PALETTE_LoadActPalette(unsigned char nAct);   // 0x00000001406D05C0
bool sub_00000001400A1550(bool bA, bool bB);   // 0x00000001400A1550
struct Slot_1400AEC30
{
    void* aEntries[8];                      // 0x00
};
extern Slot_1400AEC30 g_0000000141EDBBE0[0x80];   // 0x0000000141EDBBE0
struct Unit_140080390
{
    int nUnitId;                            // 0x000
    char pad004[0x658 - 0x004];
    Unit_140080390* pListNext;              // 0x658
};
struct Room_140080390
{
    char pad00000[0x138];
    Unit_140080390* pUnitFirst;             // 0x138
    char pad00140[0x18F68 - 0x140];
    int bUpdated;                           // 0x18F68
};
void* sub_000000014030CBC0(unsigned long long nKey);   // 0x000000014030CBC0
struct ByteList_140080390
{
    const unsigned char* pFirst;
    const unsigned char* pLast;
};
struct Notifier_140080390
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Notify(int nUnitId, const ByteList_140080390& tFlags);   // +0x28
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
void sub_000000014030A300(int nUnitId);   // 0x000000014030A300
void sub_000000014030C890(int nArg);   // 0x000000014030C890

inline Unit_140080390* FindUnit(Room_140080390* pRoom, int nUnitId)
{
    for (Unit_140080390* pUnit = pRoom->pUnitFirst; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->nUnitId == nUnitId)
            return pUnit;
    }
    return nullptr;
}

static __forceinline bool Reload()
{
    PALETTE_LoadActPalette(0);
    sub_00000001400A1550(true, false);
    const unsigned int nMode = g_0000000141D68240;
    if (nMode == 0 || nMode == 5 || nMode == 7)
    {
        int nLoaded = 0;
        void** ppEntries = &g_0000000141EDBBE0[0].aEntries[0];
        for (int i = 0; i < 0x400; ++i, ++ppEntries)
        {
            unsigned long long nKey = (unsigned long long)*ppEntries;
            if (nKey + 1 <= 1)
                continue;
            ++nLoaded;
            Room_140080390* pRoom = (Room_140080390*)sub_000000014030CBC0(nKey);
            D2_ASSERT(pRoom);
            for (Unit_140080390* pUnit = pRoom->pUnitFirst; pUnit;)
            {
                Unit_140080390* pNext = pUnit->pListNext;
                const int nUnitId = pUnit->nUnitId;
                if (FindUnit(pRoom, nUnitId))
                {
                    unsigned char nFlag = 6;
                    ByteList_140080390 tFlags = { &nFlag, &nFlag + 1 };
                    reinterpret_cast<Notifier_140080390*>(g_0000000141A04A30)->Notify(pUnit->nUnitId, tFlags);
                    sub_000000014030A300(pUnit->nUnitId);
                }
                pUnit = pNext;
            }
            pRoom->bUpdated = 1;
        }
        sub_000000014030C890(0);
        if (nLoaded)
            return false;
    }
    return true;
}

// Reloads the act palette and, in the game modes that keep rooms, tells every unit of every loaded room again; true when none was loaded.
// 0x0000000140080390
bool sub_0000000140080390()
{
    if (!g_0000000141D6826D)
        return false;
    return Reload();
}
