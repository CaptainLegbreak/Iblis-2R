struct D2GameStrc{char gap[0x16c];unsigned contextCounter;};
struct D2UnitStrc {int type,cls;unsigned id;int mode;char pad10[0xD8];int ownerType,ownerId;char padF0[0x34];unsigned flags,flagsEx;unsigned context;};
D2UnitStrc*sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
int sub_00000001402D8770(void* pObject, void* pData, void* pArg);   // 0x00000001402D8770

inline D2UnitStrc*Owner(D2GameStrc*g,D2UnitStrc*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return sub_00000001403772D0(g,u->ownerType,u->ownerId);}
inline unsigned NextContext(D2GameStrc*game){if(!game)return~0u;unsigned old=game->contextCounter;unsigned next=old==0x7ffffffeu?1:old+1;game->contextCounter=next;return next;}

// Runs the check on the unit and its owner: 0 gives the unit a new context number and returns 4, 1 returns 10, and
// anything else returns 1.
// 0x00000001403FD360
int sub_00000001403FD360(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg)
{
    switch (sub_00000001402D8770(pUnit, Owner(pGame, pUnit), pArg))
    {
    case 0:
    {
        unsigned nContext = NextContext(pGame);
        if (pUnit)
            pUnit->context = nContext;
        return 4;
    }
    case 1:
        return 10;
    default:
        return 1;
    }
}
