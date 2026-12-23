// Client sound: finds a channel link of kind nType for pUnit. A free link whose 0x14064DB40 check fails is reset and
// taken; otherwise the busiest link of that kind with the lowest priority is taken from its sound when pUnit outranks it.

struct Link_14010D650;
struct Guarded_14064DB40;

// The link's first member is the guarded object 0x14064DB40 checks.
struct Owner_14064DB40
{
    Guarded_14064DB40* pGuarded;            // 0x00

    bool sub_000000014064DB40();   // 0x000000014064DB40
};

#pragma pack(push, 1)
struct Unit_14010D650
{
    char pad00[0x0C];
    unsigned long long nOrder;  // 0x0C
    char pad14[0x20 - 0x14];
    float fVolume;              // 0x20
    char pad24[0x34 - 0x24];
    Link_14010D650* pLink;      // 0x34
    int nState;                 // 0x3C
    unsigned int nAge;          // 0x40
    char pad44[0x48 - 0x44];
    unsigned short nPriority;   // 0x48
    char pad4A[0x52 - 0x4A];
    int n52;                    // 0x52
};

struct Link_14010D650
{
    void* p00;                  // 0x00
    char pad08[0x10 - 0x08];
    int nKind;                  // 0x10
    Unit_14010D650* pUnit;      // 0x14
    char pad1C[0x34 - 0x1C];
};
#pragma pack(pop)

int sub_000000014064E080(Link_14010D650* pLink);   // 0x000000014064E080
void sub_000000014064C150(Link_14010D650* pLink);   // 0x000000014064C150

extern Link_14010D650* g_00000001419EBAE0;   // 0x00000001419EBAE0
// iblis: differs this is the data pointer of that array, typed with the 0x34-byte links this loop walks
extern unsigned long long g_00000001419EBAE8;   // 0x00000001419EBAE8

inline bool IsLowerPriority(const Unit_14010D650* pBest, const Unit_14010D650* pOther)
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

inline bool OutranksLink(const Unit_14010D650* pUnit, const Unit_14010D650* pOther)
{
    if (pUnit->nPriority > pOther->nPriority)
        return true;
    if (pUnit->nPriority < pOther->nPriority)
        return false;
    return pUnit->nOrder > pOther->nOrder;
}

// 0x00000001401AC580
Link_14010D650* sub_00000001401AC580(Unit_14010D650* pUnit, int nKind)
{
    for (unsigned long long i = 0; i < g_00000001419EBAE8; ++i)
    {
        Link_14010D650* pLink = &g_00000001419EBAE0[i];
        if (!pLink->pUnit && pLink->nKind == nKind && !((Owner_14064DB40*)pLink)->sub_000000014064DB40())
        {
            sub_000000014064C150(pLink);
            return pLink;
        }
    }

    Link_14010D650* pBest = nullptr;
    for (unsigned long long i = 0; i < g_00000001419EBAE8; ++i)
    {
        Link_14010D650* pLink = &g_00000001419EBAE0[i];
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
                pBest->pUnit->n52 = sub_000000014064E080(pBest);
            sub_000000014064C150(pBest);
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
