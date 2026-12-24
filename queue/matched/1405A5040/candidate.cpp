extern "C" long _InterlockedIncrement(volatile long* pAddend);
#pragma intrinsic(_InterlockedIncrement)
struct Counted_1405A5040 { void* vtbl; volatile long nRefs; };
struct Ref_1405A5040
{
    Counted_1405A5040* pObj;
    Ref_1405A5040* sub_00000001405A5040(const Ref_1405A5040* pOther);
};

// 0x00000001405A5040
Ref_1405A5040* Ref_1405A5040::sub_00000001405A5040(const Ref_1405A5040* pOther)
{
    pObj = pOther->pObj;
    if (pObj)
        _InterlockedIncrement(&pObj->nRefs);
    return this;
}
