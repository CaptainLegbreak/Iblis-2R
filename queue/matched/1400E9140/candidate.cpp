// Finds the party group the current player is in, clears its party id and marks it dirty and asks the party panel to rebuild its
// list. Returns the group.
#include "D2Assert.h"
struct Node_00000001400E7DA0 { int nId; Node_00000001400E7DA0* pNext; };
struct Unit_00000001400E7DA0
{
    char pad0[0x48];
    int nId;                                // 0x48
    char pad4C[0x5A - 0x4C];
    unsigned short wPartyId;                // 0x5A
    char pad5C[0x68 - 0x5C];
    int nDirty;                             // 0x68
    char pad6C[0x78 - 0x6C];
    Node_00000001400E7DA0* pNodes;          // 0x78
    char pad80[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;           // 0x148
};
extern Unit_00000001400E7DA0* g_0000000141ED4900;   // 0x0000000141ED4900
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Unit;
struct UnitHeader_1400E9140
{
    char pad00[8];
    int nUnitId;                            // 0x08
};
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_00000001400E89A0();   // 0x00000001400E89A0
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

inline Unit_00000001400E7DA0* FindGroup_1400E9140(Unit_00000001400E7DA0* pFirst, int nUnitId)
{
    if (nUnitId == -1)
        return nullptr;
    for (Unit_00000001400E7DA0* pGroup = pFirst; pGroup; pGroup = pGroup->pNext)
    {
        if (pGroup->nId == nUnitId)
            return pGroup;
        for (Node_00000001400E7DA0* pNode = pGroup->pNodes; pNode; pNode = pNode->pNext)
        {
            if (pNode->nId == nUnitId)
                return pGroup;
        }
    }
    return nullptr;
}

// 0x00000001400E9140
Unit_00000001400E7DA0* sub_00000001400E9140()
{
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    Unit_00000001400E7DA0* pGroup = nullptr;
    if (pPlayer)
    {
        const int nUnitId = ((UnitHeader_1400E9140*)pPlayer)->nUnitId;
        Unit_00000001400E7DA0* pFirst = g_0000000141ED4900;
        if (nUnitId != -1 && pFirst)
            pGroup = FindGroup_1400E9140(pFirst, nUnitId);
    }
    D2_ASSERT(pGroup);
    pGroup->wPartyId = 0xFFFF;
    pGroup->nDirty = 1;
    sub_00000001400E89A0();
    auto target = sub_00000001400649B0("artyPanelMessage", 0xaf640d4c86023fcfull);
    auto action = sub_00000001400649B0("ebuildList", 0xaf640f4c86024335ull);
    Message m;
    m.target = target;
    m.data = nullptr;
    m.flag = true;
    m.action = action;
    if (g_0000000141EF6910)
    {
        using Dispatch = void(*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, &m);
    }
    if (m.data)
    {
        using Free = void(*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
    return pGroup;
}
