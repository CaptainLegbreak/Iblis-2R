extern "C" long _InterlockedIncrement(volatile long* pAddend);
#pragma intrinsic(_InterlockedIncrement)
struct Counted_140614030 { void* vtbl; volatile long nRefs; };
struct Ref_140614030
{
    Counted_140614030* pObj;
    Ref_140614030* sub_0000000140614030(const Ref_140614030* pOther);
};

// 0x0000000140614030
Ref_140614030* Ref_140614030::sub_0000000140614030(const Ref_140614030* pOther)
{
    pObj = pOther->pObj;
    if (pObj)
        _InterlockedIncrement(&pObj->nRefs);
    return this;
}
