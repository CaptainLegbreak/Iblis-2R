#include <intrin.h>

extern long long g_0000000141E0F1C8;   // 0x0000000141E0F1C8

struct TypeEntry_140F86510
{
    void* p00;
    long long nType;                        // 0x08
    void* p10;
};

struct TypeInfo_140F86510
{
    char unk00[0x10];
    TypeEntry_140F86510* pEntries;          // 0x10
    unsigned int nEntries;                  // 0x18
};

struct Object_140F86510
{
    virtual void Slot0();
    virtual void Destroy();
    virtual void Slot2();
    virtual void Slot3();
    virtual long long GetType();
    long volatile nRefs;                    // 0x08
};

struct Ref_140F86510
{
    Object_140F86510* p;
    Ref_140F86510() : p(nullptr) {}
    Ref_140F86510(Object_140F86510* pObject) : p(pObject)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    Ref_140F86510(const Ref_140F86510& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    Ref_140F86510& operator=(const Ref_140F86510& tOther)
    {
        Object_140F86510* pNew = tOther.p;
        if (pNew)
            _InterlockedIncrement(&pNew->nRefs);
        Object_140F86510* pOld = p;
        p = pNew;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
            pOld->Destroy();
        return *this;
    }
    ~Ref_140F86510()
    {
        Object_140F86510* pObject = p;
        if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
            pObject->Destroy();
    }
};

struct Container_140F86510
{
    char unk00[0x18];
    Object_140F86510** pObjects;            // 0x18
    unsigned int nObjects;                  // 0x20

    Ref_140F86510 Find()
    {
        long long nType = g_0000000141E0F1C8;
        Object_140F86510** pEnd = pObjects + nObjects;
        Object_140F86510** p = pObjects;
        for (; p != pEnd; ++p)
        {
            if (*p && (*p)->GetType() == nType)
                break;
        }
        return Ref_140F86510(p != pEnd ? *p : nullptr);
    }
    __declspec(noinline) Ref_140F86510 FindOfType();
};

static inline bool IsA_140F86510(Object_140F86510* pObject)
{
    TypeInfo_140F86510* pInfo = reinterpret_cast<TypeInfo_140F86510*>(pObject->GetType());
    if (!pInfo)
        return false;
    for (unsigned int i = 0; i < pInfo->nEntries; ++i)
    {
        if (pInfo->pEntries[i].nType == g_0000000141E0F1C8)
            return true;
    }
    return false;
}

// Finds the held object whose type is g_0000000141E0F1C8's and returns a new reference to it if it really is one.
// 0x0000000140F86510
Ref_140F86510 Container_140F86510::FindOfType()
{
    Ref_140F86510 tFound = Find();
    if (tFound.p && IsA_140F86510(tFound.p))
        return tFound;
    return Ref_140F86510();
}
