using size_t = unsigned long long;
inline void* operator new(size_t, void* pStorage) noexcept { return pStorage; }

struct D2UnitStrc;
using UniqueModifierHandler = void (*)(D2UnitStrc* pUnit, int nModifier, int bLeader);
using BoundUniqueModifierHandler = void (*)(D2UnitStrc* pUnit, int nModifier, bool bLeader);

extern const int g_0000000141D1DF80[4]; // 0x0000000141D1DF80
extern UniqueModifierHandler g_0000000142395FE0[]; // 0x0000000142395FE0
void sub_000000014049E960(D2UnitStrc* pUnit, int nModifier, bool bLeader); // 0x000000014049E960

struct UniqueModifierFunctionVTable;
extern const UniqueModifierFunctionVTable g_0000000141D1E868; // 0x0000000141D1E868

struct VisitUnitPlaceholder { VisitUnitPlaceholder() {} };
struct UniqueModifierArguments
{
    bool bLeader;
    int nModifier;
    VisitUnitPlaceholder tUnit;
};
struct BoundUniqueModifier
{
    BoundUniqueModifierHandler pfModifier;
    UniqueModifierArguments tArgs;

    BoundUniqueModifier(BoundUniqueModifierHandler pf, int nModifier) : pfModifier(pf)
    {
        tArgs.bLeader = false;
        tArgs.nModifier = nModifier;
    }

    BoundUniqueModifier(BoundUniqueModifier&& tOther) : pfModifier(tOther.pfModifier), tArgs(tOther.tArgs) {}
};
struct UniqueModifierFunctionImpl
{
    const UniqueModifierFunctionVTable* pVTable;
    BoundUniqueModifier tBound;
};
struct ChronicleFunctionStorage
{
    unsigned long long nTaggedPointer;
    struct { UniqueModifierFunctionImpl* pCallable; size_t n2, n3, n4; } tStorage;
};

void* sub_0000000140231730_AllocateStorage(ChronicleFunctionStorage* pStorage, size_t nSize, size_t nAlign, bool bAllowInline); // 0x0000000140231730
void sub_00000001404A5680(D2UnitStrc* pLeader, ChronicleFunctionStorage* pVisit); // 0x00000001404A5680

static __forceinline void ApplyStartModifier(D2UnitStrc* pLeader, int nModifier)
{
    const UniqueModifierHandler pfn = g_0000000142395FE0[nModifier];
    if (pfn)
        pfn(pLeader, nModifier, true);

    BoundUniqueModifier tBound(sub_000000014049E960, nModifier);
    ChronicleFunctionStorage tVisit;
    tVisit.nTaggedPointer = 1;
    auto* pImpl = static_cast<UniqueModifierFunctionImpl*>(
        sub_0000000140231730_AllocateStorage(&tVisit, sizeof(UniqueModifierFunctionImpl), alignof(UniqueModifierFunctionImpl), true));
    new (&pImpl->tBound) BoundUniqueModifier(static_cast<BoundUniqueModifier&&>(tBound));
    pImpl->pVTable = &g_0000000141D1E868;
    sub_00000001404A5680(pLeader, &tVisit);
}

// 0x000000014049E780
void MONSTERUNIQUE_ApplyStartModifiers(D2UnitStrc* pLeader)
{
    const int* pModifier = g_0000000141D1DF80;
    for (size_t nRemaining = 4; nRemaining != 0; --nRemaining, ++pModifier)
        ApplyStartModifier(pLeader, *pModifier);
}
