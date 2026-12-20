extern "C" float ceilf(float); // 0x1415A72F8
struct Data{char gap[0x10];short total;char gap12[2];float current;};
struct D2UnitStrc{int dwUnitType;char gap4[0xC];Data*data;};
struct Record_1400DD730{union{char aData[0x1CC];struct{char gap0[0x5C];int dwParam[5],dwHitPar[3],dwCltParam[5],dwCltHitPar[3],dwDmgParam[2];unsigned serverCalc,clientCalc;char gapAC[0x10];unsigned rangeCalc;char gapC0[0x108];unsigned lengthCalc;};};};
using D2MissilesTxt=Record_1400DD730;
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
int MinPhysical(unsigned char,D2UnitStrc*,D2UnitStrc*,int,int); // 0x1402DB5D0
int MaxPhysical(unsigned char,D2UnitStrc*,D2UnitStrc*,int,int); // 0x1402DB760
int MinElem(unsigned char,D2UnitStrc*,D2UnitStrc*,int,int); // 0x1402DB8F0
int MaxElem(unsigned char,D2UnitStrc*,D2UnitStrc*,int,int); // 0x1402DBA80
int MISSILE_EvaluateMissileFormula(unsigned char,D2UnitStrc*,D2UnitStrc*,unsigned,int,int); // 0x1402C1B20
// Complete existing verifiedLength2DBC10, private link models actual ignoredtwo inputslots without fabricatedcallcarriers or droppedformals. Fullhelper mustindependentlycompare too.
// 0x1402DBC10
static __declspec(noinline) int sub_00000001402DBC10(unsigned char version,int,int,int id,int level){auto record=sub_00000001400DD730(version,id);if(!record)return 0;const int*values=(const int*)(record->aData+0x144);if(level<=0)return values[0];int result;if(level>16)result=(level-16)*values[3]+8*values[2]+7*values[1];else if(level>8)result=(level-8)*values[2]+7*values[1];else result=(level-1)*values[1];return values[0]+result;}
inline int Length(unsigned char version,D2UnitStrc*m,D2UnitStrc*o,int id,int level){return sub_00000001402DBC10(version,(int)reinterpret_cast<unsigned long long>(m),(int)reinterpret_cast<unsigned long long>(o),id,level);}
// iblis: differs primaryLength API carries missile/owner pointers; complete independently verifiedcallee consumes NEITHER correspondingcanonicalintslot. Physicalview narrows onlytheseprovablyunusedslots whilepreservingallfiveinputs. No helperpurity/clobber inference fromdeclarationalone.
inline int SKILLS_CalcDiminishingValue(int level,int param,int max){int value=param+(max-param)*(110*level/(level+6))/100;if(value>max)value=max;return value;}
inline int Type(D2UnitStrc*u){if(!u)return 6;return u->dwUnitType;}
inline int FramesLeft(D2UnitStrc*u){if(!u||Type(u)!=3)return 0;auto d=u->data;if(!d)return 0;return(int)ceilf(d->current/40.f);}
inline int Remaining(D2UnitStrc*u){if(!u||Type(u)!=3)return 0;auto d=u->data;if(!d)return 0;int n=FramesLeft(u);return d->total-n;}
// Full primaryCommonMissile966..1075(43cases), moderncase28 rangeformula +43client/44server/45lengthcalc/46elapsed actuallocalextensions fromthis knownbody. Directformulainterpreter remainsopaque verified2C1B20; no unknown/protected/crypto work. Sixactualinputs independentlyprovednewexact2C1AD0 callback/source3B4A90.
// non-original: explicit shared record-formula control arm mirrors the observed backward-sharing of these four actual calculator fields; all six call inputs retained.
// 0x1402DBF10
int sub_00000001402DBF10(unsigned char version,D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned char nParamId, int nMissileId, int nLevel)
{
    int nResult;
    unsigned calc;
    {
    if (pMissile && pMissile->dwUnitType != 3)
    {
        return 0;
    }

    D2MissilesTxt* pMissilesTxtRecord = sub_00000001400DD730(version,nMissileId);
    if (!pMissilesTxtRecord)
    {
        return 0;
    }

    switch (nParamId)
    {
    case 0: nResult = pMissilesTxtRecord->dwParam[0];
    goto Done;
    case 1: nResult = pMissilesTxtRecord->dwParam[1];
    goto Done;
    case 2: nResult = pMissilesTxtRecord->dwParam[2];
    goto Done;
    case 3: nResult = pMissilesTxtRecord->dwParam[3];
    goto Done;
    case 4: nResult = pMissilesTxtRecord->dwParam[4];
    goto Done;
    case 5: nResult = pMissilesTxtRecord->dwCltParam[0];
    goto Done;
    case 6: nResult = pMissilesTxtRecord->dwCltParam[1];
    goto Done;
    case 7: nResult = pMissilesTxtRecord->dwCltParam[2];
    goto Done;
    case 8: nResult = pMissilesTxtRecord->dwCltParam[3];
    goto Done;
    case 9: nResult = pMissilesTxtRecord->dwCltParam[4];
    goto Done;
    case 10: nResult = pMissilesTxtRecord->dwHitPar[0];
    goto Done;
    case 11: nResult = pMissilesTxtRecord->dwHitPar[1];
    goto Done;
    case 12: nResult = pMissilesTxtRecord->dwHitPar[2];
    goto Done;
    case 13: nResult = pMissilesTxtRecord->dwCltHitPar[0];
    goto Done;
    case 14: nResult = pMissilesTxtRecord->dwCltHitPar[1];
    goto Done;
    case 15: nResult = pMissilesTxtRecord->dwCltHitPar[2];
    goto Done;
    case 16: nResult = pMissilesTxtRecord->dwDmgParam[0];
    goto Done;
    case 17: nResult = pMissilesTxtRecord->dwDmgParam[1];
    goto Done;
    case 18: nResult = nLevel;
    goto Done;
    case 19: nResult = MinElem(version,pMissile,pOwner,nMissileId,nLevel) >> 8;
    goto Done;
    case 20: nResult = MaxElem(version,pMissile,pOwner,nMissileId,nLevel) >> 8;
    goto Done;
    case 21: nResult = Length(version,pMissile,pOwner,nMissileId,nLevel);
    goto Done;
    case 22: nResult = MinElem(version,pMissile,pOwner,nMissileId,nLevel);
    goto Done;
    case 23: nResult = MaxElem(version,pMissile,pOwner,nMissileId,nLevel);
    goto Done;
    case 24: nResult = MinPhysical(version,pMissile,pOwner,nMissileId,nLevel) >> 8;
    goto Done;
    case 25: nResult = MaxPhysical(version,pMissile,pOwner,nMissileId,nLevel) >> 8;
    goto Done;
    case 26: nResult = MinPhysical(version,pMissile,pOwner,nMissileId,nLevel);
    goto Done;
    case 27: nResult = MaxPhysical(version,pMissile,pOwner,nMissileId,nLevel);
    goto Done;
    case 28: calc=pMissilesTxtRecord->rangeCalc;
    EvaluateRecordFormula:
    nResult=MISSILE_EvaluateMissileFormula(version,pMissile,pOwner,calc,nMissileId,nLevel);
    goto Done;
    case 29: nResult = pMissilesTxtRecord->dwParam[0] + (nLevel - 1) * pMissilesTxtRecord->dwParam[1];
    goto Done;
    case 30: nResult = SKILLS_CalcDiminishingValue(nLevel, pMissilesTxtRecord->dwParam[0], pMissilesTxtRecord->dwParam[1]);
    goto Done;
    case 31: nResult = pMissilesTxtRecord->dwParam[2] + (nLevel - 1) * pMissilesTxtRecord->dwParam[3];
    goto Done;
    case 32: nResult = SKILLS_CalcDiminishingValue(nLevel, pMissilesTxtRecord->dwParam[2], pMissilesTxtRecord->dwParam[3]);
    goto Done;
    case 33: nResult = pMissilesTxtRecord->dwCltParam[0] + (nLevel - 1) * pMissilesTxtRecord->dwCltParam[1];
    goto Done;
    case 34: nResult = SKILLS_CalcDiminishingValue(nLevel, pMissilesTxtRecord->dwCltParam[0], pMissilesTxtRecord->dwCltParam[1]);
    goto Done;
    case 35: nResult = pMissilesTxtRecord->dwCltParam[2] + (nLevel - 1) * pMissilesTxtRecord->dwCltParam[3];
    goto Done;
    case 36: nResult = SKILLS_CalcDiminishingValue(nLevel, pMissilesTxtRecord->dwCltParam[2], pMissilesTxtRecord->dwCltParam[3]);
    goto Done;
    case 37: nResult = pMissilesTxtRecord->dwHitPar[0] + (nLevel - 1) * pMissilesTxtRecord->dwHitPar[1];
    goto Done;
    case 38: nResult = SKILLS_CalcDiminishingValue(nLevel, pMissilesTxtRecord->dwHitPar[0], pMissilesTxtRecord->dwHitPar[1]);
    goto Done;
    case 39: nResult = pMissilesTxtRecord->dwCltHitPar[0] + (nLevel - 1) * pMissilesTxtRecord->dwCltHitPar[1];
    goto Done;
    case 40: nResult = SKILLS_CalcDiminishingValue(nLevel, pMissilesTxtRecord->dwCltHitPar[0], pMissilesTxtRecord->dwCltHitPar[1]);
    goto Done;
    case 41: nResult = pMissilesTxtRecord->dwDmgParam[0] + (nLevel - 1) * pMissilesTxtRecord->dwDmgParam[1];
    goto Done;
    case 42: nResult = SKILLS_CalcDiminishingValue(nLevel, pMissilesTxtRecord->dwDmgParam[0], pMissilesTxtRecord->dwDmgParam[1]);
    goto Done;
    case 43:calc=pMissilesTxtRecord->clientCalc;goto EvaluateRecordFormula;
    case 44:calc=pMissilesTxtRecord->serverCalc;goto EvaluateRecordFormula;
    case 45:calc=pMissilesTxtRecord->lengthCalc;goto EvaluateRecordFormula;
    case 46:nResult=Remaining(pMissile);goto Done;
    }

    nResult = 0;
    }
Done:
    return nResult;
}