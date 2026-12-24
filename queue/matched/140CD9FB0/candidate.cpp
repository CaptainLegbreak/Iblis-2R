
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        _ReadWriteBarrier();
        const T t = tValue;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T operator=(T t)
    {
        _ReadWriteBarrier();
        tValue = t;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T volatile* operator&() { return &tValue; }
    __forceinline T const volatile* operator&() const { return &tValue; }
};
struct Data_140CD9FB0
{
    char pad0[8];
    Atomic<long> nCount;                    // 0x08
};

struct Source_140CD9FB0
{
    char pad00[0xA4];
    unsigned int nSet;                      // 0xA4
    unsigned int nChanged;                  // 0xA8
    char padAC[0xd8 - 0xAC];
    void* pValue;                           // 0xd8
};

struct Entry_140CD9FB0
{
    char pad0[8];
    Data_140CD9FB0* pData;                        // 0x08
    Source_140CD9FB0* pSource;                    // 0x10
};

// A reference to an entry.
struct EntryRef_140CD9FB0
{
    Entry_140CD9FB0* pEntry;

    bool IsEmpty() const { return pEntry->pData ? pEntry->pData->nCount == 0 : true; }
    Source_140CD9FB0* GetSource() const { return pEntry->pSource; }
};

struct Owner_140CD5180
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual bool NeedsRefresh(EntryRef_140CD9FB0* pRef);   // 0x1B0
};
struct EntryRef_140CD5180;
bool sub_0000000140CD5180(Owner_140CD5180* pOwner, EntryRef_140CD5180* pRef, int nMode);   // 0x0000000140CD5180

// Unless the owner asks for a refresh: sets one pointer of the entry's source, marks it as set and changed, then has the
// owner apply it.
// 0x0000000140CD9FB0
bool sub_0000000140CD9FB0(Owner_140CD5180* pOwner, EntryRef_140CD9FB0* pRef, void* pValue)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    if (pOwner->NeedsRefresh(pRef))
        return false;
    Source_140CD9FB0* pSource = pRef->GetSource();
    if (!pSource)
        return false;
    pSource->pValue = pValue;
    pSource->nSet |= 0x400000;
    pSource->nChanged |= 0x400000;
    return sub_0000000140CD5180(pOwner, (EntryRef_140CD5180*)pRef, 0);
}
