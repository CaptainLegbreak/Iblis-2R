extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct Object_140562220
{
    char ab0000[0xA8];
    int nEntity;                            // 0xA8
};

struct SharedPtr_140562220
{
    Object_140562220* pObject;              // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    __forceinline SharedPtr_140562220(const SharedPtr_140562220& tOther) : pObject(tOther.pObject), pRefCount(tOther.pRefCount)
    {
        if (pRefCount && !AddUse(pRefCount))
            pObject = nullptr;
    }
    static __forceinline bool AddUse(RefCount_0000000140847080* pCount)
    {
        long nUses = pCount->nUses;
        while (nUses != 0)
        {
            const long nOld = _InterlockedCompareExchange(&pCount->nUses, nUses + 1, nUses);
            if (nOld == nUses)
                return true;
            nUses = nOld;
        }
        return false;
    }
    __forceinline ~SharedPtr_140562220()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};
struct Registry_140580D80;
struct Unit
{
    int nType;                              // 0x00
    int nClassId;                           // 0x04
    int nUnitId;                            // 0x08
    int nMode;                              // 0x0C
    char unk10[0x40 - 0x10];
    void* pSkill;                           // 0x40
    char unk48[0x58 - 0x48];
    int nSkillMode;                         // 0x58
    char unk5C[0x68 - 0x5C];
    unsigned short w68;                     // 0x68
};
void sub_0000000140293F90(Unit*, unsigned*, unsigned*, int*);   // 0x0000000140293F90
int sub_000000014054A6D0(Unit* unit, unsigned type, unsigned shownType, int mode);   // 0x000000014054A6D0
float sub_000000014054A8D0(Unit* unit, unsigned type, unsigned classId, int value, unsigned short w68, void* data, int extra);   // 0x000000014054A8D0
// iblis: differs it returns its speed factor in xmm0, which this caller passes on
struct Checker_140562220
{
    bool sub_0000000140562220(SharedPtr_140562220 pObject, void* pUnused, Registry_140580D80* pRegistry, int nKind, int nCode);   // 0x0000000140562220
    void sub_00000001405627B0(SharedPtr_140562220 pObject, Unit* pUnit, Registry_140580D80* pRegistry, int nKind, int nCode, float fSpeed);   // 0x00000001405627B0
    void sub_0000000140562060(SharedPtr_140562220 pObject, Unit* pUnit, Registry_140580D80* pRegistry, bool bForce);
};
__forceinline int GetMode(Unit* pUnit)
{
    if (!pUnit)
        return 0;
    if ((unsigned)pUnit->nType <= 1 && pUnit->pSkill)
        return pUnit->nSkillMode;
    return pUnit->nMode;
}

// 0x0000000140562060
void Checker_140562220::sub_0000000140562060(SharedPtr_140562220 pObject, Unit* pUnit, Registry_140580D80* pRegistry, bool bForce)
{
    unsigned nUnitType;
    unsigned nType;
    unsigned nClassId;
    int nMode;
    if (pUnit == nullptr)
    {
        nUnitType = 6;
        nClassId = -1;
        nType = nUnitType;
        nMode = 0;
    }
    else
    {
        nUnitType = pUnit->nType;
        nClassId = pUnit->nClassId;
        nType = nUnitType;
        if (nUnitType <= 1 && pUnit->pSkill)
            nMode = pUnit->nSkillMode;
        else
            nMode = pUnit->nMode;
    }
    sub_0000000140293F90(pUnit, &nType, &nClassId, &nMode);
    nMode = sub_000000014054A6D0(pUnit, nUnitType, nType, nMode);
    if (!bForce && !sub_0000000140562220(pObject, nullptr, pRegistry, nType, nMode))
        return;
    const float fSpeed = sub_000000014054A8D0(pUnit, nType, nClassId, nMode, pUnit->w68, pRegistry, pObject.pObject->nEntity);
    sub_00000001405627B0(pObject, pUnit, pRegistry, nType, nMode, fSpeed);
}
