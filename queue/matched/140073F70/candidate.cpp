#include "D2Assert.h"
extern unsigned char g_0000000141C79061;   // 0x0000000141C79061
extern int g_0000000141C7909C;   // 0x0000000141C7909C
int PALETTE_LoadActPalette(unsigned char nAct);   // 0x0000000140660A20
bool sub_0000000140090E20(bool bA, bool bB);   // 0x0000000140090E20
struct Slot_14009DE20
{
    void* aEntries[8];                      // 0x00
};
extern Slot_14009DE20 g_0000000141DEC970[0x80];   // 0x0000000141DEC970
struct Unit_140073F70
{
    int nUnitId;                            // 0x000
    char pad004[0x658 - 0x004];
    Unit_140073F70* pListNext;              // 0x658
};
struct Room_140073F70
{
    char pad00000[0x138];
    Unit_140073F70* pUnitFirst;             // 0x138
    char pad00140[0x18F68 - 0x140];
    int bUpdated;                           // 0x18F68
};
void* sub_00000001402C3DA0(unsigned long long nKey);   // 0x00000001402C3DA0
struct ByteList_140073F70
{
    const unsigned char* pFirst;
    const unsigned char* pLast;
};
struct Notifier_140073F70
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Notify(int nUnitId, const ByteList_140073F70& tFlags);   // +0x28
};
extern char g_0000000141915830[];   // 0x0000000141915830
void sub_00000001402C1710(int nUnitId);   // 0x00000001402C1710
void sub_00000001402C3A70(int nArg);   // 0x00000001402C3A70

inline Unit_140073F70* FindUnit(Room_140073F70* pRoom, int nUnitId)
{
    for (Unit_140073F70* pUnit = pRoom->pUnitFirst; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->nUnitId == nUnitId)
            return pUnit;
    }
    return nullptr;
}

static __forceinline bool Reload()
{
    PALETTE_LoadActPalette(0);
    sub_0000000140090E20(true, false);
    const unsigned int nMode = g_0000000141C7909C;
    if (nMode == 0 || nMode == 5 || nMode == 7)
    {
        int nLoaded = 0;
        void** ppEntries = &g_0000000141DEC970[0].aEntries[0];
        for (int i = 0; i < 0x400; ++i, ++ppEntries)
        {
            unsigned long long nKey = (unsigned long long)*ppEntries;
            if (nKey + 1 <= 1)
                continue;
            ++nLoaded;
            Room_140073F70* pRoom = (Room_140073F70*)sub_00000001402C3DA0(nKey);
            D2_ASSERT(pRoom);
            for (Unit_140073F70* pUnit = pRoom->pUnitFirst; pUnit;)
            {
                Unit_140073F70* pNext = pUnit->pListNext;
                const int nUnitId = pUnit->nUnitId;
                if (FindUnit(pRoom, nUnitId))
                {
                    unsigned char nFlag = 6;
                    ByteList_140073F70 tFlags = { &nFlag, &nFlag + 1 };
                    reinterpret_cast<Notifier_140073F70*>(g_0000000141915830)->Notify(pUnit->nUnitId, tFlags);
                    sub_00000001402C1710(pUnit->nUnitId);
                }
                pUnit = pNext;
            }
            pRoom->bUpdated = 1;
        }
        sub_00000001402C3A70(0);
        if (nLoaded)
            return false;
    }
    return true;
}

// Reloads the act palette and, in the game modes that keep rooms, tells every unit of every loaded room again; true when none was loaded.
// 0x0000000140073F70
bool sub_0000000140073F70()
{
    if (!g_0000000141C79061)
        return false;
    return Reload();
}
