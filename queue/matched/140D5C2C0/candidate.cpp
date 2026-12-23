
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
struct Data_0000000140D5C2C0
{
    char pad0[8];
    Atomic<long> nCount;   // 0x08
};

struct Source_0000000140D5C2C0
{
    void* pHandle;   // 0x00
    char pad8[0x24];
    float fValue;   // 0x2C
};

struct Entry_0000000140D5C2C0
{
    char pad0[8];
    Data_0000000140D5C2C0* pData;   // 0x08
    Source_0000000140D5C2C0* pSource;   // 0x10
};

// A reference to an entry.
struct EntryRef_0000000140D5C2C0
{
    Entry_0000000140D5C2C0* pEntry;

    bool IsEmpty() const { return pEntry->pData ? pEntry->pData->nCount == 0 : true; }
    Source_0000000140D5C2C0* GetSource() const { return pEntry->pSource; }
};

class Owner_0000000140D5C2C0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual bool NeedsRefresh(EntryRef_0000000140D5C2C0* pRef);   // vtable slot 0x1B0
};

int sub_0000000140D815E0(unsigned long long nHandle, int* pnValue);   // 0x0000000140D815E0

// Reads the entry's value, refreshing it from its source first when the owner asks for that.
// 0x0000000140D5C2C0
bool sub_0000000140D5C2C0(Owner_0000000140D5C2C0* pOwner, EntryRef_0000000140D5C2C0* pRef, float* pValue)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;

    Source_0000000140D5C2C0* pSource = pRef->GetSource();
    if (!pSource)
        return false;

    if (!pOwner->NeedsRefresh(pRef))
    {
        *pValue = pSource->fValue;
        return true;
    }

    int nError = sub_0000000140D815E0((unsigned long long)pSource->pHandle, (int*)pValue);
    if (nError == 0)
        pSource->fValue = *pValue;
    return nError == 0;
}
