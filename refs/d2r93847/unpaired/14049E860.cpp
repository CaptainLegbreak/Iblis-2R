using Size = unsigned long long;

struct D2UnitStrc;
using UniqueModHandler = void (*)(D2UnitStrc*, int, int);
using UniqueModDispatch = void (*)(D2UnitStrc*, int, bool);
extern UniqueModHandler g_0000000142395FE0[]; // 0x0000000142395FE0
void sub_000000014049E960(D2UnitStrc* pUnit, int nMod, bool bLeader); // 0x000000014049E960

struct ChronicleFunctionStorage
{
    Size nTaggedPointer;
    Size nStorage08;
    Size nStorage10;
    Size nStorage18;
    Size nStorage20;

    __forceinline ChronicleFunctionStorage() : nTaggedPointer(1) {}
};
struct D2UniqueModCallableVTable;
extern const D2UniqueModCallableVTable g_0000000141D1E868; // 0x0000000141D1E868

struct D2UniqueModPlaceholder {};
struct D2UniqueModBinding
{
    bool bLeader;
    int nMod;
    D2UniqueModPlaceholder tUnit;
};
struct D2UniqueModBind
{
    UniqueModDispatch pfInvoke;
    D2UniqueModBinding tBound;
};
struct D2UniqueModCallable
{
    const D2UniqueModCallableVTable* pVTable;
    UniqueModDispatch pfInvoke;
    D2UniqueModBinding tBound;
};

unsigned char* MONSTERS_GetUniqueModifiers(D2UnitStrc* pUnit); // 0x000000014038E310
void* sub_0000000140231730_AllocateStorage(ChronicleFunctionStorage* pStorage, Size nSize, Size nAlign, bool bAllowInline); // 0x0000000140231730
void sub_00000001404A5680(D2UnitStrc* pUnit, ChronicleFunctionStorage* pFunction); // 0x00000001404A5680

// 0x000000014049E860
void MONSTERUNIQUE_ApplyStartModifiers(D2UnitStrc* pUnit)
{
    const unsigned char* pMods = MONSTERS_GetUniqueModifiers(pUnit);
    if (!pMods)
        return;

    for (long long i = 0; i < 9; ++i)
    {
        const int nMod = pMods[i];
        if (!nMod)
            break;

        auto pfStart = g_0000000142395FE0[nMod];
        if (pfStart)
            pfStart(pUnit, nMod, 1);

        D2UniqueModBind tBind;
        tBind.pfInvoke = sub_000000014049E960;
        tBind.tBound.bLeader = false;
        tBind.tBound.nMod = nMod;
        ChronicleFunctionStorage tFunction;
        auto* pCall = static_cast<D2UniqueModCallable*>(sub_0000000140231730_AllocateStorage(&tFunction, sizeof(D2UniqueModCallable), alignof(D2UniqueModCallable), true));
        pCall->tBound = tBind.tBound;
        pCall->pfInvoke = tBind.pfInvoke;
        pCall->pVTable = &g_0000000141D1E868;
        sub_00000001404A5680(pUnit, &tFunction);
    }
}

