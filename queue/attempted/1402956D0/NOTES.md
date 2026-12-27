
## 2r-s48u (claude-cloud-l2), 2026-12-13 09:33:20

Closest: candidate.cpp (MISSILE_GetData + SetSkillLevel/SetSkill inlines, then the table call). Control flow and
size match; only register choice differs (original keeps the level in eax and the skill in eax+r10d, ours uses r8d/r9d).
Plain `if (p && type==3 && p->pData)` setters give a shorter body (74 B) because the first load is not hoisted.
Tried: ternary / negated getter, indexing the table twice, a local for the index, __forceinline. All give the same code.

## 2r-lanes0709-esk (esk), 2026-12-19 20:27:26

IMPORTANT correctedidentity vs old16claudenotes: actualData3C/38 are initializerargument/identifier copiedfromDescriptor74/70, NOTskill/levelC/E. Fullprimary bothclient1316E0/server407790 creators finalpInitFunc(Unit*,int) contract +actualownedwhole99B flow independentlysupportordinaryinitializerpersist-and-dispatch role. Actualtwoinputs Unit*,Descriptor*, allretained; existingtable14163DB10 opaque/unsized, no count/entries/callbackbody read or inferred. One genuinelyfresh nullableUnitType accessor hypothesis (newexact127C60) tested2 sourceguards: Type-only rawshape differs; fullu&&Type GetData source103/native99 withR8/R9 values vsnativeEAX/R10 remains. Stockmatch firstreports indexedglobalref at+53 original0x100325FE4, but sourceinspection shows relocation shiftedbecause ownbody103B vs99, not evidence of wrongreferenceimage/toolbug. Do NOT change verifier/normalizer or replay old16 direct/ternary/forceinline families. Full modernpersistent setter model labellednonoriginal and sourceprefix extents explicit. Private completecurrent source: lanes0709/1402956D0-initializer-negative.cpp, SHA256 c6a14fb5a357bd8997a62e1e55d1602fa069a51c29e23a5808d8c2086afc708d. NoEQUAL; boundedrelease.

## 2r-k7wd (claude), 2026-12-27 08:28:16Z

Finished source, not equal yet (see the release reason):

```cpp
// Gives a new missile its two values from the request, then runs the start-up function of its kind, if there is one.
struct MissileData
{
    char _unk0x00[0x38];
    int nClass;                             // 0x38
    int nLevel;                             // 0x3C
};

struct Unit
{
    int nType;                              // 0x00
    char _unk0x04[0xC];
    MissileData* pMissileData;              // 0x10
};

struct MissileRequest_1402956D0
{
    char _unk0x00[0x70];
    int nClass;                             // 0x70
    int nLevel;                             // 0x74
};

typedef void (*MissileStart_1402956D0)(Unit* pMissile, int nLevel);
extern const MissileStart_1402956D0 g_000000014156FC80[];   // 0x000000014156FC80

inline int UnitGetType(const Unit* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->nType;
}

inline void MissileSetLevel(Unit* pMissile, int nLevel)
{
    if (!pMissile || UnitGetType(pMissile) != 3)
        return;
    MissileData* pData = pMissile->pMissileData;
    if (pData)
        pData->nLevel = nLevel;
}

inline void MissileSetClass(Unit* pMissile, int nClass)
{
    if (!pMissile || UnitGetType(pMissile) != 3)
        return;
    MissileData* pData = pMissile->pMissileData;
    if (pData)
        pData->nClass = nClass;
}

// 0x00000001402956D0
void sub_00000001402956D0(Unit* pMissile, const MissileRequest_1402956D0* pRequest)
{
    MissileSetLevel(pMissile, pRequest->nLevel);
    MissileSetClass(pMissile, pRequest->nClass);
    if (g_000000014156FC80[pRequest->nClass])
        g_000000014156FC80[pRequest->nClass](pMissile, pRequest->nLevel);
}
```
