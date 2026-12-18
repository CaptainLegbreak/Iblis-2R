// 0x0000000140462A40  Source/D2Game/Missiles/MissMode.cpp
// D2R missile batching (Immolation Arrow burst, see 0x1404640F0): creates a missile, hands it to the caller's
// callback, and collects it in a batch of eight; a full batch is sent on (0x1404640F0) and emptied first. The
// body of a lambda whose closure holds the batch; the bc::function argument is passed by value and destroyed here.
#include "D2Assert.h"

using Size = unsigned long long;

struct D2GameStrc;
struct D2UnitStrc;
struct D2MissileStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

template <typename T, int N>
struct D2BlzArray
{
    T aValues[N];

    __forceinline T& operator[](Size n)
    {
        if (!(n < N))
        {
            if ([&](...) -> bool
            {
#line 155 "package_cache\\blz\\3.11.4\\include\\blz\\array.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < N" };
                const Size nSize = N;
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return aValues[n];
    }
};

struct MissileCallbackObject
{
    virtual ~MissileCallbackObject();
    virtual void Invoke(D2UnitStrc** ppMissile);
};

struct MissileCallback
{
    unsigned long long nTaggedObject;
    unsigned char aInlineData[0x20];

    __forceinline MissileCallbackObject* GetObject()
    {
        if (static_cast<unsigned char>(nTaggedObject) & 1)
            return reinterpret_cast<MissileCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<MissileCallbackObject*>(this);
    }

    void Reset();   // 0x000000014007F5F0

    __forceinline void operator()(D2UnitStrc* pMissile)
    {
        if (GetObject())
        {
            D2UnitStrc* pArg = pMissile;   // the argument forwarded to the callable (stored just before the call)
            GetObject()->Invoke(&pArg);
        }
    }

    __forceinline ~MissileCallback()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~MissileCallbackObject();
            Reset();
        }
    }
};

struct MissileBatch
{
    D2UnitStrc* pUnit;                               // +0x00
    D2UnitStrc* pTarget;                             // +0x08
    void* pArg;                                      // +0x10
    unsigned short nArg;                              // +0x18
    D2BlzArray<D2UnitStrc*, 8> aMissiles;            // +0x20
    unsigned int nCount;                             // +0x60
};

D2UnitStrc* sub_00000001405371A0(D2GameStrc* pGame, D2MissileStrc* pMissileParams);   // 0x00000001405371A0
void sub_00000001404640F0(D2UnitStrc* pUnit, D2UnitStrc** ppMissile, unsigned char nCount, D2UnitStrc* pTarget, void* pArg, unsigned short nArg);   // 0x00000001404640F0
// iblis: differs the third parameter is the missile count (a byte): this caller passes 8, 0x140557510 passes 1 (declared bool there)

// 0x0000000140462A40
void sub_0000000140462A40(MissileBatch* pBatch, D2GameStrc* pGame, D2MissileStrc* pMissileParams, MissileCallback tCallback)
{
    D2UnitStrc* pMissile = sub_00000001405371A0(pGame, pMissileParams);
    if (pMissile)
    {
        tCallback(pMissile);

        if (pBatch->nCount == 8)
        {
            sub_00000001404640F0(pBatch->pUnit, pBatch->aMissiles.aValues, 8, pBatch->pTarget, pBatch->pArg, pBatch->nArg);
            pBatch->nCount = 0;
        }

        pBatch->aMissiles[pBatch->nCount] = pMissile;
        ++pBatch->nCount;
    }
}
