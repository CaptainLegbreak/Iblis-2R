struct Value_140188130
{
    char unk0x00[0x10];
    int* pValue;                                // 0x10
};

struct Node_140188130
{
    Node_140188130* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Value_140188130* pEntry;                    // 0x10
};

struct Map_140188130
{
    unsigned long long nBuckets;                // 0x00
    Node_140188130** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_140188130* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_140188130** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140188130* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }

    int GetInt(unsigned long long nKey) const
    {
        Node_140188130* pNode = Find(nKey);
        if (!pNode)
            return 0;
        return *pNode->pEntry->pValue;
    }
};
extern void* g_0000000141E076B0;   // 0x0000000141E076B0

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Unit;
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
struct SkillsTxt_140188A40
{
    char pad00[0x27];
    unsigned char b27_0 : 6;                // 0x27
    unsigned char bKeep : 1;
    unsigned char b27_7 : 1;
};
struct Skill_140188A40
{
    SkillsTxt_140188A40* pSkillsTxt;               // 0x00
};
void* sub_0000000140248AB0(Unit*, int, int);   // 0x0000000140248AB0
struct Registry_1400BD800
{
    void* pData[4];

    // Whether an id is one of the controller's own actions, not a skill.
    bool IsAction(int nId) const { return (nId >= 0x165 && nId <= 0x166) || nId == 0x172; }
};
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
void sub_0000000140124EE0(int nSlot, bool bKeep, int nSkill, int nOwner);   // 0x0000000140124EE0
struct Button_140188A40
{
    char pad000[0xB08];
    int nSkill;                             // 0xB08
    int nOwner;                             // 0xB0C
};
inline bool IsAction_140188A40(int nId) { return (nId >= 0x165 && nId <= 0x166) || nId == 0x172; }
inline Skill_140188A40* GetUnitSkill(Unit* pUnit, int nSkill, int nOwner) { return static_cast<Skill_140188A40*>(sub_0000000140248AB0(pUnit, nSkill, nOwner)); }
inline Skill_140188A40* GetSkill_140188A40(int nSkill, int nOwner)
{
    Unit* pUnit = sub_000000014006B290(g_PlayerIndex);
    return static_cast<Skill_140188A40*>(sub_0000000140248AB0(pUnit, nSkill, nOwner));
}
inline bool IsSkill_140188A40(int nSkill, char bController)
{
    if (!bController)
        return nSkill != -1;
    return nSkill != -1 && !(nSkill >= 0xD9 && nSkill <= 0xDC);
}
inline bool IsKept_140188A40(const Button_140188A40* pButton, int nSkill, char bController)
{
    bool bKeep;
    if (!(bController && IsAction_140188A40(nSkill)))
    {
        bKeep = static_cast<const Map_140188130*>(g_0000000141E076B0)->GetInt(0x7D8F57E3857C067Dull) == 1;
        if (bController && nSkill != -1)
        {
            Skill_140188A40* pSkill = GetSkill_140188A40(nSkill, pButton->nOwner);
            if (pSkill && pSkill->pSkillsTxt)
                bKeep = pSkill->pSkillsTxt->bKeep;
        }
    }
    else
        bKeep = true;
    return bKeep;
}

inline bool SetSlot_140188A40(const Button_140188A40* pButton, int nSlot)
{
    const char bController = g_0000000141DCF25F;
    const int nSkill = pButton->nSkill;
    if (!bController)
    {
        if (nSkill == -1)
            return false;
    }
    else if (nSkill == -1 || (nSkill >= 0xD9 && nSkill <= 0xDC))
        return false;
    bool bKeep = IsKept_140188A40(pButton, nSkill, bController);
    Registry_1400BD800* pRegistry = sub_00000001400BD800();
    if (pRegistry->IsAction(pButton->nSkill))
        bKeep = true;
    sub_0000000140124EE0(nSlot, bKeep, pButton->nSkill, pButton->nOwner);
    return true;
}

// Puts the button's skill on a slot of the skill bar.
// 0x0000000140188A40
bool sub_0000000140188A40(const Button_140188A40* pButton, int nSlot)
{
    return nSlot >= 0 ? SetSlot_140188A40(pButton, nSlot) : false;
}
