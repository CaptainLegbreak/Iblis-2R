// Complete SUNITDMG_FillDamageValues primary SUnitDmg.cpp1128, with observed modern gameplay fields.
// Physical prefix views do not claim original class definitions. All external APIs remain opaque.
struct D2GameStrc; struct D2SkillStrc; struct StatRow; struct StatList{char p0[0x1C];int flags;};
struct Seed{unsigned low,high;};
struct D2UnitStrc{int type,cls;char p8[0x20];Seed seed;char p30[0x58];StatList*stats;char p90[0x12D];unsigned char version;};
struct D2DamageStrc{unsigned dwHitFlags;unsigned short wResultFlags,wExtra;char opaque08[0x10];int dwPhysDamage,dwEnDmgPct,dwFireDamage,dwBurnDamage,dwBurnLen,dwLtngDamage,dwMagDamage,dwColdDamage,dwPoisDamage,dwPoisLen;char opaque40[0xD8];int dwColdLen,dwFrzLen,dwLifeLeech,dwManaLeech,dwStamLeech,dwStunLen,dwAbsLife,dwDmgTotal,unused138,dwPiercePct,dwDamageRate,unused144;unsigned char hitClassActive,nConvType;unsigned short reserved14A;int dwConvPct;};
struct MonRecord{char p0[0x3D];unsigned char flags;char p3E[0x12];short monType;};
struct HireRecord{char p0[12];int id;};
struct Entry{unsigned short layer,stat;int value;};
MonRecord* MonStats(unsigned char,int); // 0x000000014006CAE0
StatRow* FindStat(unsigned char,int); // 0x00000001400F94C0
int Base(StatList*,int,StatRow*); // 0x0000000140250EA0
int Total(StatList*,int,StatRow*); // 0x0000000140250F10
void STATLIST_SetUnitStat(D2UnitStrc*,int,int,unsigned short); // 0x0000000140254410
int RawStat(D2UnitStrc*,int,unsigned short); // 0x0000000140254590
int ItemStat(D2UnitStrc*,int,unsigned short); // 0x0000000140254600
int STATLIST_GetUnitAlignment(D2UnitStrc*); // 0x0000000140255080
int CopyStats(StatList*,int,Entry*,int); // 0x0000000140256420
int ITEMSIsA(D2UnitStrc*,int); // 0x0000000140273980
D2UnitStrc* PLAYER_GetWeaponForSkill(D2UnitStrc*); // 0x00000001402826C0
int SKILLS_GetWeaponMasteryBonus(D2UnitStrc*,D2UnitStrc*,D2SkillStrc*,int); // 0x00000001402945D0
HireRecord* Hire(unsigned char,int,int); // 0x00000001402B5C00
void PLAYER_ApplyWeaponStatsForSkill(D2UnitStrc*,int); // 0x0000000140310880
void PLAYER_RestoreWeaponStats(D2UnitStrc*,int); // 0x0000000140310AE0
unsigned TypeMatches(unsigned char,int,int); // 0x0000000140392D30
int SUNITDMG_RollDamageValueInRange(D2UnitStrc*,int,int,int,int,int); // 0x0000000140392DD0
int SUNITDMG_ApplyDamageBonuses(D2UnitStrc*,int,int,int,int,int,int,unsigned char); // 0x0000000140394F40
void ApplyStatRows(D2UnitStrc*,D2DamageStrc*,unsigned char); // 0x000000014039DE90
// iblis: differs current caller passes full source-damage byte, not the bool view used by the existing dispatcher source.
void D2GAME_MONSTER_ApplyCriticalDamage(D2UnitStrc*,D2UnitStrc*,D2DamageStrc*); // 0x000000014042E600
__forceinline int STATLIST_UnitGetStatValue(D2UnitStrc*u,int id,int){auto p=u->stats;if(!p)return 0;auto r=FindStat(u->version,id);if(!r)return 0;return Total(p,id<<16,r);}
__forceinline int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc*u,int id,int layer){return ItemStat(u,id,(unsigned short)layer);}
__forceinline unsigned Roll(Seed*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return(unsigned)n;}
__forceinline unsigned SEED_RollInRange(Seed*s,int lo,int hi){if(hi<=lo)return lo;int n=hi-lo;if((n-1)&n)return Roll(s)%(unsigned)n+lo;return (Roll(s)&(n-1))+lo;}
__forceinline unsigned SEED_RollLimitedRandomNumber(Seed*s,int n){if(n<=0)return 0;if((n-1)&n)return Roll(s)%(unsigned)n;return Roll(s)&(n-1);}
__forceinline unsigned ITEMS_RollLimitedRandomNumber(Seed*s,int n){return SEED_RollLimitedRandomNumber(s,n);}
__forceinline int DATATBLS_ApplyRatio(int v,int m,int d){if(!d)return 0;if(v>0x100000){if(d<=(v>>4))return m*(v/d);return(int)(v*(long long)m/d);}if(m>0x10000){if(d>(m>>4))return(int)(v*(long long)m/d);return v*(m/d);}return m*v/d;}
__forceinline int SUNITDMG_AddStatDamage(int a,int bonus,int minPct,int maxPct,int damage,int b,D2UnitStrc*u){int hi=RawStat(u,b,0)<<8;if(hi<8)return damage<0?0:damage;int lo=RawStat(u,a,0)<<8;if(bonus!=-1){int p=RawStat(u,bonus,0);minPct+=p;maxPct+=p;}return SUNITDMG_RollDamageValueInRange(u,lo,hi,minPct,maxPct,damage);}
__forceinline void SUNITDMG_ApplyDamageTargetAc(D2UnitStrc*a,D2UnitStrc*d){int n=ItemStat(a,120,0);if(n){auto r=FindStat(d->version,31);int old=0;if(r){auto st=d->stats;if(st)old=Base(st,31<<16,r);}int v=old+n;STATLIST_SetUnitStat(d,31,v<0?0:v,0);}}
__forceinline MonRecord* Record(D2UnitStrc*u){if(u->type!=1)return nullptr;return MonStats(u->version,u->cls);}
__forceinline void SUNITDMG_AddDemonDamagePercent(D2UnitStrc*a,D2UnitStrc*d,D2DamageStrc*p){auto r=Record(d);if(r&&(r->flags&32)){int n=STATLIST_UnitGetStatValue(a,121,0);if(n>0)p->dwEnDmgPct+=n;}}
__forceinline void SUNITDMG_AddUndeadDamagePercent(D2DamageStrc*p,D2UnitStrc*a,D2UnitStrc*d){auto r=Record(d);if(r&&((r->flags&8)||(r->flags&16))){int n=0;auto w=PLAYER_GetWeaponForSkill(a);if(w&&ITEMSIsA(w,57))n=50;n+=ItemStat(a,122,0);if(n>0)p->dwEnDmgPct+=n;}}
__forceinline void SUNITDMG_AddMonTypeDamagePercent(D2UnitStrc*a,D2DamageStrc*p,D2UnitStrc*d){if(d->type==1){auto r=MonStats(a->version,d->cls);if(r&&r->monType>0){Entry entries[128];int type=r->monType;int count=0;auto st=a->stats;if(st&&st->flags<0)count=CopyStats(st,180,entries,128);for(int i=0;i<count;++i)if(TypeMatches(a->version,entries[i].layer,type))p->dwEnDmgPct+=entries[i].value;}}}
__forceinline int MONSTERS_GetHirelingTypeId(D2UnitStrc*u){if(u->type!=1)return 0;auto r=Hire(u->version,u->version!=1,u->cls);return r?r->id:0;}
// 0x00000001403955A0
void sub_00000001403955A0(D2GameStrc* pGame,D2UnitStrc* pAttacker,D2UnitStrc* pDefender,D2DamageStrc* pDamage,int nWeapon,unsigned char nSrcDam)
{
    if (!pAttacker || !pDefender) return;
    if (!nSrcDam) nSrcDam=128;
    PLAYER_ApplyWeaponStatsForSkill(pAttacker,nWeapon);
    const int nAttackerType=pAttacker->type;
    const int nDefenderType=pDefender->type;
    pDamage->dwHitFlags|=0x20;
    if ((!nAttackerType || STATLIST_GetUnitAlignment(pAttacker)==2) && nDefenderType==1)
    {
        SUNITDMG_ApplyDamageTargetAc(pAttacker, pDefender);
        SUNITDMG_AddDemonDamagePercent(pAttacker, pDefender, pDamage);
        SUNITDMG_AddUndeadDamagePercent(pDamage,pAttacker,pDefender);
        SUNITDMG_AddMonTypeDamagePercent(pAttacker,pDamage,pDefender);
    }
    if(!(pDamage->dwHitFlags&1))
    {
        pDamage->dwPhysDamage=SUNITDMG_ApplyDamageBonuses(pAttacker,1,0,0,0,pDamage->dwEnDmgPct,pDamage->dwPhysDamage,nSrcDam);
        if(!nWeapon)
        {
            D2UnitStrc* pWeapon=PLAYER_GetWeaponForSkill(pAttacker);
            if(pWeapon)
            {
                int nChance=SKILLS_GetWeaponMasteryBonus(pAttacker,pWeapon,0,2);
                if(nChance>0 && SEED_RollInRange(&pAttacker->seed,0,100)<nChance) goto critical;
            }
        }
        {
            int nChance=STATLIST_UnitGetStatValue(pAttacker,337,0);
            if(nChance>0 && SEED_RollInRange(&pAttacker->seed,0,100)<nChance) goto critical;
            nChance=STATLIST_UnitGetItemStatOrSkillStatValue(pAttacker,141,0);
            if(nChance<=0 || SEED_RollInRange(&pAttacker->seed,0,100)>=nChance) goto elemental;
        }
critical:
        pDamage->dwPhysDamage*=2;
        pDamage->wResultFlags|=0x2000;
    }
elemental:
    if(nSrcDam!=128)
    {
        pDamage->dwFireDamage=SUNITDMG_AddStatDamage(48,329,0,0,pDamage->dwFireDamage,49,pAttacker)*nSrcDam/128;
        pDamage->dwLtngDamage=SUNITDMG_AddStatDamage(50,330,0,0,pDamage->dwLtngDamage,51,pAttacker)*nSrcDam/128;
        pDamage->dwColdDamage=SUNITDMG_AddStatDamage(54,331,0,0,pDamage->dwColdDamage,55,pAttacker)*nSrcDam/128;
        pDamage->dwMagDamage=SUNITDMG_AddStatDamage(52,357,0,0,pDamage->dwMagDamage,53,pAttacker)*nSrcDam/128;
    }
    else
    {
        pDamage->dwFireDamage=SUNITDMG_AddStatDamage(48,329,0,0,pDamage->dwFireDamage,49,pAttacker);
        pDamage->dwLtngDamage=SUNITDMG_AddStatDamage(50,330,0,0,pDamage->dwLtngDamage,51,pAttacker);
        pDamage->dwColdDamage=SUNITDMG_AddStatDamage(54,331,0,0,pDamage->dwColdDamage,55,pAttacker);
        pDamage->dwMagDamage=SUNITDMG_AddStatDamage(52,357,0,0,pDamage->dwMagDamage,53,pAttacker);
    }
    int bHireling=MONSTERS_GetHirelingTypeId(pAttacker);
    if(nAttackerType==1 && !bHireling)
    {
        if(!(pDamage->dwHitFlags&4)) pDamage->dwLifeLeech+=SUNITDMG_AddStatDamage(60,-1,0,0,pDamage->dwLifeLeech,61,pAttacker)*nSrcDam/128;
        if(!(pDamage->dwHitFlags&8)) pDamage->dwManaLeech+=SUNITDMG_AddStatDamage(62,-1,0,0,pDamage->dwManaLeech,63,pAttacker)*nSrcDam/128;
        if(!(pDamage->dwHitFlags&16)) pDamage->dwStamLeech+=SUNITDMG_AddStatDamage(64,-1,0,0,pDamage->dwStamLeech,65,pAttacker)*nSrcDam/128;
    }
    else if(!nAttackerType || bHireling)
    {
        if(!(pDamage->dwHitFlags&4)) pDamage->dwLifeLeech+=STATLIST_UnitGetStatValue(pAttacker,60,0);
        if(!(pDamage->dwHitFlags&8)) pDamage->dwManaLeech+=STATLIST_UnitGetStatValue(pAttacker,62,0);
        if(STATLIST_UnitGetStatValue(pAttacker,103,0)) pDamage->dwHitFlags|=0x100;
        if(STATLIST_UnitGetStatValue(pAttacker,104,0)) pDamage->dwHitFlags|=0x200;
        if(STATLIST_UnitGetStatValue(pAttacker,106,0)) pDamage->dwHitFlags|=0x400;
    }
    ApplyStatRows(pAttacker,pDamage,nSrcDam);
    int nPoisonMin=STATLIST_UnitGetStatValue(pAttacker,57,0);
    int nPoisonMax=STATLIST_UnitGetStatValue(pAttacker,58,0);
    int nPoisonPct=0;
    if(nPoisonMax>0) nPoisonPct=STATLIST_UnitGetStatValue(pAttacker,332,0);
    pDamage->dwPoisDamage=SUNITDMG_RollDamageValueInRange(pAttacker,nPoisonMin,nPoisonMax,nPoisonPct,nPoisonPct,pDamage->dwPoisDamage)*nSrcDam/128;
    if(pDamage->dwPoisDamage)
    {
        int nOverride=STATLIST_UnitGetStatValue(pAttacker,101,0);
        if(nOverride>0) pDamage->dwPoisLen+=nOverride;
        else
        {
            pDamage->dwPoisLen+=STATLIST_UnitGetStatValue(pAttacker,59,0);
            int nCount=STATLIST_UnitGetStatValue(pAttacker,326,0);
            if(nCount>1) pDamage->dwPoisLen/=nCount;
        }
    }
    if(pDamage->dwColdDamage>0) pDamage->dwColdLen+=STATLIST_UnitGetStatValue(pAttacker,56,0)*nSrcDam/128;
    if(!pDamage->dwStunLen) pDamage->dwStunLen+=STATLIST_UnitGetStatValue(pAttacker,66,0)*nSrcDam/128;
    int nBurn=pDamage->dwBurnDamage*nSrcDam+316;
    nBurn+=ITEMS_RollLimitedRandomNumber(&pAttacker->seed,1);
    pDamage->dwBurnDamage+=(nBurn<0 ? 0:nBurn)/128;
    if(pDamage->dwBurnLen) pDamage->dwBurnLen+=STATLIST_UnitGetStatValue(pAttacker,315,0)*nSrcDam/128;
    if((unsigned char)pDamage->nConvType>0)
    {
        int nConverted=DATATBLS_ApplyRatio(pDamage->dwPhysDamage,pDamage->dwConvPct,100);
        pDamage->dwPhysDamage-=nConverted;
        pDamage->dwPhysDamage=pDamage->dwPhysDamage<=0 ? 0:pDamage->dwPhysDamage;
        unsigned char nType=pDamage->nConvType;
        if(nType==10) nType=(unsigned char)SEED_RollLimitedRandomNumber(&pAttacker->seed,5)+1;
        switch(nType)
        {
        case 1:pDamage->dwFireDamage+=nConverted;break;
        case 2:pDamage->dwLtngDamage+=nConverted;break;
        case 3:pDamage->dwMagDamage+=nConverted;break;
        case 4:pDamage->dwColdDamage+=nConverted;pDamage->dwColdLen=pDamage->dwColdLen<50 ? 50:pDamage->dwColdLen;break;
        case 5:pDamage->dwPoisDamage+=nConverted/8;pDamage->dwPoisLen=pDamage->dwPoisLen<50 ? 50:pDamage->dwPoisLen;break;
        case 11:pDamage->dwFireDamage+=nConverted;pDamage->dwBurnLen=pDamage->dwBurnLen<50 ? 50:pDamage->dwBurnLen;break;
        case 12:pDamage->dwColdDamage+=nConverted;pDamage->dwFrzLen=pDamage->dwFrzLen<50 ? 50:pDamage->dwFrzLen;break;
        }
    }
    D2GAME_MONSTER_ApplyCriticalDamage(pAttacker,pDefender,pDamage);
    PLAYER_RestoreWeaponStats(pAttacker,nWeapon);
}
