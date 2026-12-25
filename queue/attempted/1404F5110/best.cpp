extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nNew, long nOld);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

// The reference counts of a shared object.
class __declspec(novtable) RefCount_1404F5110
{
public:
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses; // 0x08
    long nWeaks;   // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nSeen = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nSeen == nCount)
                return true;
            nCount = nSeen;
        }
        return false;
    }
    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};

template <class T> struct SharedRef_1404F5110
{
    T* pObject;            // 0x00
    RefCount_1404F5110* pRefCount;   // 0x08

    SharedRef_1404F5110() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_1404F5110(T* p, RefCount_1404F5110* c) : pObject(p), pRefCount(c) {}
    SharedRef_1404F5110(const SharedRef_1404F5110& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef_1404F5110(SharedRef_1404F5110&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    T* operator->() const { return pObject; }
    ~SharedRef_1404F5110()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_1404F5110* const p = pRefCount;
            p->Destroy();
            const int nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Handle_14089E520
{
    void* pObject;                          // 0x00
    RefCount_1404F5110* pRep;               // 0x08

    Handle_14089E520() {}
    ~Handle_14089E520()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Owner_1404EB430
{
    // The last argument is one that the callee never reads; its value is not known.
    Handle_14089E520 sub_00000001404EB430(unsigned long long nId, bool bFilter, void* pUnused4);   // 0x00000001404EB430
};
struct SharedPtr_1400869B0;
__declspec(noalias) SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
struct Animation_1404F5110
{
    char a00[0xA8];
    unsigned int nEntity;                      // 0xA8
};
typedef SharedRef_1404F5110<Animation_1404F5110> AnimationRef_1404F5110;
struct Unit
{
    int nType;                                 // 0x00
    int nClassId;                              // 0x04
    char a08[4];
    int nMode;                                 // 0x0C
    char a10[0x30];
    void* pSkill;                              // 0x40
    char a48[0x10];
    int nSequence;                             // 0x58
    char a5C[0xC];
    short nRate;                               // 0x68
    char a6A[0x6E];
    unsigned long long nId;                    // 0xD8
    char aE0[0xDD];
    unsigned char nVersion;                    // 0x1BD

    int GetMode() const { return nType <= 1u && pSkill ? nSequence : nMode; }
};
__declspec(noalias) bool sub_00000001404F3A20(Owner_1404EB430* pUnused0, AnimationRef_1404F5110 tAnimation, Unit* pUnit, void* pRegistry);   // 0x00000001404F3A20
float sub_00000001404DBFB0(Unit* pUnit, void* pRegistry, int nEntity, int nMode);   // 0x00000001404DBFB0
// iblis: differs the caller takes its result from xmm0
struct Unit_1404F5040;
__declspec(noalias) void sub_00000001404F5040(void* pUnused, Unit_1404F5040** ppUnit, void* pRegistry, float fValue);   // 0x00000001404F5040
struct Record_1400C5F30
{
    char a00[0xC6];
    short nBaseRate;                           // 0xC6
};
__declspec(noalias) Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
__declspec(noalias) void sub_0000000140512080(AnimationRef_1404F5110 tTarget, void* pProperty, float tValue);   // 0x0000000140512080
struct sub_0000000140035C70_StringData;
extern sub_0000000140035C70_StringData* g_0000000141D277D8;   // 0x0000000141D277D8

// The animation that a unit plays now.
inline AnimationRef_1404F5110 GetAnimation(Owner_1404EB430* pOwner, const Unit* pUnit)
{
    AnimationRef_1404F5110 t;
    if (pUnit)
        sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(&t), (SharedPtr_1400869B0*)(&(const Handle_14089E520&)pOwner->sub_00000001404EB430(pUnit->nId, true, nullptr)));
    return t;
}

// Starts the animation of a unit again for its mode, with the unit's own rate for a monster.
// 0x00000001404F5110
void sub_00000001404F5110(Owner_1404EB430* pOwner, Unit* pUnit, void* pRegistry)
{
    if (!pUnit)
        return;
    const AnimationRef_1404F5110 t = GetAnimation(pOwner, pUnit);
    if (t.pObject && sub_00000001404F3A20(nullptr, t, pUnit, pRegistry))
    {
        const float fValue = sub_00000001404DBFB0(pUnit, pRegistry, t.pObject->nEntity, pUnit->GetMode());
        sub_00000001404F5040(nullptr, (Unit_1404F5040**)&t, pRegistry, fValue);
        if (pUnit->nType == 3)
        {
            const Record_1400C5F30* const pRecord = sub_00000001400C5F30(pUnit->nVersion, pUnit->nClassId);
            if (pRecord)
            {
                const float fRate = (float)pUnit->nRate / (float)(unsigned short)((pRecord->nBaseRate << 8) / 1024);
                sub_0000000140512080(t, &g_0000000141D277D8, fRate);
            }
        }
    }
}
