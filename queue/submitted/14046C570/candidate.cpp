struct Unit;
struct StatList;
struct Game_14046C570 { char pad0[0x106]; unsigned char version; };
struct Owner_14046C570
{
    Game_14046C570* pGame;              // 0x00
    Unit* pCaster;                      // 0x08
    char pad10[0x8];
    struct Record_14046C570* pRecord;   // 0x18
};

struct Record_14046C570
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    int n08;                            // 0x08
    int n0C;                            // 0x0C
    int n10;                            // 0x10
    int aStat[5];                       // 0x14
    int n28;                            // 0x28
    int aValue[5];                      // 0x2C
};

struct Unit;
struct Curse{Unit*caster;Unit*target;int skill,level,duration,stat,value,state;void*callback;};
static_assert(sizeof(Curse)==48,"state effect request");

int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254220
struct Event_1403EACC0;
void ApplyState(Event_1403EACC0*); // 0x1403AEF40
// The tree declares ApplyState as void; this caller uses the state list it returns.
inline StatList* Apply(Curse*c){using Fn=StatList*(*)(Event_1403EACC0*);return reinterpret_cast<Fn>(ApplyState)(reinterpret_cast<Event_1403EACC0*>(c));}

// 0x000000014046C570
int sub_000000014046C570(Owner_14046C570* pOwner, Unit* pTarget)
{
    Record_14046C570* pRecord = pOwner->pRecord;
    Curse tCurse;
    tCurse.caster = pOwner->pCaster;
    tCurse.callback = nullptr;
    int nSkill = pRecord->n00;
    tCurse.target = pTarget;
    tCurse.skill = nSkill;
    tCurse.level = pRecord->n04;
    tCurse.duration = pRecord->n08;
    tCurse.stat = pRecord->n10;
    tCurse.value = pRecord->n28;
    tCurse.state = pRecord->n0C;
    StatList* pList = Apply(&tCurse);
    for (int i = 0; i < 5; ++i)
    {
        int nStat = pRecord->aStat[i];
        if (nStat != -1 && pList)
            STATLIST_SetStatValue(pOwner->pGame->version, pList, nStat, pRecord->aValue[i], 0);
    }
    return 1;
}
