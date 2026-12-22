// Checks a requirement that needs weapons in both hands: true when the requirement asks for neither, otherwise the
// unit's two hand items (minus the one the inventory has chosen, for requirement types 4 and 5) must pass the pair
// check one way round or the other; with flag 0x20 one of them must also be of item type 0x2D.
struct Unit { int nType; int nClass; int nId; };
struct Inventory { unsigned signature; char pad04[0x34]; int nItemId; };
struct Grid { char pad00[0x18]; Unit** slots; };
struct GridInfo;
extern GridInfo g_GridInfo; // 0x0000000141995918
struct Info;
Grid* sub_0000000140285100(Inventory*,unsigned long long,const Info*); // 0x0000000140285100
int IsA(void*,int); // 0x0000000140273980
Unit* sub_0000000140286B70(Inventory* pInventory);   // 0x0000000140286B70
inline Unit* GetCandidate(Inventory* p,bool second){ if(p->signature!=0x1020304)return nullptr; auto grid=sub_0000000140285100(p,0,(const Info*)&g_GridInfo); if(!grid)return nullptr; return grid->slots[second?5:4]; }

struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0

struct Requirement_140290910
{
    unsigned short nType;                   // 0x00
    char pad02[0x29 - 0x02];
    unsigned char nFlags;                   // 0x29
    char pad2A[0x38 - 0x2A];
    short nCount38;                         // 0x38
    char pad3A[0x44 - 0x3A];
    short nCount44;                         // 0x44
};

int sub_0000000140290690(Unit* pFirst, Unit* pSecond, Requirement_140290910* pRequirement, int bSecond);   // 0x0000000140290690

// 0x0000000140290910
bool sub_0000000140290910(Unit_14027D6D0* pUnit, Requirement_140290910** ppRequirement)
{
    if (!ppRequirement)
        return false;
    Requirement_140290910* pRequirement = *ppRequirement;
    if (!pRequirement)
        return false;
    if (pRequirement->nCount44 <= 0 && pRequirement->nCount38 <= 0)
        return true;

    Inventory* pInventory = (Inventory*)sub_000000014027D6D0(pUnit);
    if (!pInventory)
        return false;

    Unit* pLeft = GetCandidate(pInventory, false);
    Unit* pRight = GetCandidate(pInventory, true);
    if ((unsigned short)(pRequirement->nType - 4) <= 1)
    {
        Unit* pChosen = sub_0000000140286B70(pInventory);
        if (pChosen == pLeft)
            pLeft = nullptr;
        else if (pChosen == pRight)
            pRight = nullptr;
    }

    if ((*ppRequirement)->nFlags & 0x20)
    {
        if (!pLeft || !IsA(pLeft, 0x2D))
        {
            if (!pRight || !IsA(pRight, 0x2D))
                return false;
        }
    }

    if (sub_0000000140290690(pLeft, pRight, pRequirement, 0))
        return sub_0000000140290690(pRight, pLeft, pRequirement, 1) != 0;
    if (!sub_0000000140290690(pLeft, pRight, pRequirement, 1))
        return false;
    return sub_0000000140290690(pRight, pLeft, pRequirement, 0) != 0;
}
