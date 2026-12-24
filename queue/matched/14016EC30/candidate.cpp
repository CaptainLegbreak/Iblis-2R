// Client sound: finds a channel link of kind nType for pUnit. A free link whose 0x1405DE220 check fails is reset and
// taken; otherwise the busiest link of that kind with the lowest priority is taken from its sound when pUnit outranks it.

struct Link_1400EE290;
struct Guarded_1405DE220;

// The link's first member is the guarded object 0x1405DE220 checks.
struct Owner_1405DE220
{
    Guarded_1405DE220* pGuarded;            // 0x00

    bool sub_00000001405DE220();   // 0x00000001405DE220
};

#pragma pack(push, 1)
struct Unit_1400EE290
{
    char pad00[0x0C];
    unsigned long long nOrder;  // 0x0C
    char pad14[0x20 - 0x14];
    float fVolume;              // 0x20
    char pad24[0x34 - 0x24];
    Link_1400EE290* pLink;      // 0x34
    int nState;                 // 0x3C
    unsigned int nAge;          // 0x40
    char pad44[0x48 - 0x44];
    unsigned short nPriority;   // 0x48
    char pad4A[0x52 - 0x4A];
    int n52;                    // 0x52
};

struct Link_1400EE290
{
    void* p00;                  // 0x00
    char pad08[0x10 - 0x08];
    int nKind;                  // 0x10
    Unit_1400EE290* pUnit;      // 0x14
    char pad1C[0x34 - 0x1C];
};
#pragma pack(pop)

int sub_00000001405DE760(Link_1400EE290* pLink);   // 0x00000001405DE760
void sub_00000001405DC830(Link_1400EE290* pLink);   // 0x00000001405DC830

extern Link_1400EE290* g_00000001418FCA70;   // 0x00000001418FCA70
// iblis: differs this is the data pointer of that array, typed with the 0x34-byte links this loop walks
extern unsigned long long g_00000001418FCA78;   // 0x00000001418FCA78

inline bool IsLowerPriority(const Unit_1400EE290* pBest, const Unit_1400EE290* pOther)
{
    if (pBest->nPriority > pOther->nPriority)
        return true;
    if (pBest->nPriority < pOther->nPriority)
        return false;
    if (pBest->fVolume < pOther->fVolume)
        return true;
    if (pBest->fVolume > pOther->fVolume)
        return false;
    if (pBest->nAge > pOther->nAge)
        return true;
    if (pBest->nAge < pOther->nAge)
        return false;
    return pBest->nOrder > pOther->nOrder;
}

inline bool OutranksLink(const Unit_1400EE290* pUnit, const Unit_1400EE290* pOther)
{
    if (pUnit->nPriority > pOther->nPriority)
        return true;
    if (pUnit->nPriority < pOther->nPriority)
        return false;
    return pUnit->nOrder > pOther->nOrder;
}

// 0x000000014016EC30
Link_1400EE290* sub_000000014016EC30(Unit_1400EE290* pUnit, int nKind)
{
    for (unsigned long long i = 0; i < g_00000001418FCA78; ++i)
    {
        Link_1400EE290* pLink = &g_00000001418FCA70[i];
        if (!pLink->pUnit && pLink->nKind == nKind && !((Owner_1405DE220*)pLink)->sub_00000001405DE220())
        {
            sub_00000001405DC830(pLink);
            return pLink;
        }
    }

    Link_1400EE290* pBest = nullptr;
    for (unsigned long long i = 0; i < g_00000001418FCA78; ++i)
    {
        Link_1400EE290* pLink = &g_00000001418FCA70[i];
        if (pLink->nKind == nKind && pLink->pUnit)
        {
            if (!pBest || IsLowerPriority(pBest->pUnit, pLink->pUnit))
            {
                pBest = pLink;
            }
        }
    }

    if (!pBest)
        return nullptr;

    if (OutranksLink(pUnit, pBest->pUnit))
    {
        if (pBest->p00)
        {
            if (pBest->pUnit)
                pBest->pUnit->n52 = sub_00000001405DE760(pBest);
            sub_00000001405DC830(pBest);
        }
        if (pBest->pUnit)
        {
            pBest->pUnit->nState = 2;
            pBest->pUnit->pLink = 0;
            pBest->pUnit = 0;
        }
        return pBest;
    }
    return nullptr;
}
