#include <intrin.h>

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct SRWLOCK { void* Ptr; };
extern SRWLOCK g_0000000141E07690;   // 0x0000000141E07690

// A shared object's reference counts (std::_Ref_count_base).
struct RefCount_1405DCB20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    __forceinline void Decref()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};

template <class T> __forceinline void Swap_1405DCB20(T& a, T& b)
{
    T t = static_cast<T&&>(a);
    a = static_cast<T&&>(b);
    b = static_cast<T&&>(t);
}

// A std::shared_ptr to a sound.
struct Link_1400EE290
{
    void* pObject;                          // 0x00
    RefCount_1405DCB20* pRep;               // 0x08

    __forceinline ~Link_1400EE290()
    {
        if (RefCount_1405DCB20* p = pRep)
            p->Decref();
    }
    __forceinline Link_1400EE290(Link_1400EE290&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline Link_1400EE290() : pObject(nullptr), pRep(nullptr) {}
    __forceinline void Swap(Link_1400EE290& tOther)
    {
        Swap_1405DCB20(pObject, tOther.pObject);
        Swap_1405DCB20(pRep, tOther.pRep);
    }
    __forceinline Link_1400EE290& operator=(Link_1400EE290&& tOther)
    {
        Link_1400EE290(static_cast<Link_1400EE290&&>(tOther)).Swap(*this);
        return *this;
    }
    __forceinline void Reset()
    {
        Link_1400EE290().Swap(*this);
    }
};
void sub_00000001405DC830(Link_1400EE290* pLink);   // 0x00000001405DC830

struct Vector_141527AB0
{
    Link_1400EE290* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
};
extern Vector_141527AB0 g_0000000141D39D20;   // 0x0000000141D39D20

// Stops the sound, takes it out of the list of live sounds (the last one moves into its place) and lets go of it.
// 0x00000001405DCB20
void sub_00000001405DCB20(Link_1400EE290* pSound)
{
    if (!pSound || !pSound->pObject)
        return;
    sub_00000001405DC830(pSound);
    AcquireSRWLockExclusive(&g_0000000141E07690);
    Link_1400EE290* p = g_0000000141D39D20.pData;
    Link_1400EE290* pEnd = p + g_0000000141D39D20.nSize;
    for (; p != pEnd; ++p)
        if (p->pObject == pSound->pObject)
            break;
    Link_1400EE290* pLast = pEnd - 1;
    if (p != pLast)
        *p = static_cast<Link_1400EE290&&>(*pLast);
    --g_0000000141D39D20.nSize;
    pLast->~Link_1400EE290();
    pSound->Reset();
    ReleaseSRWLockExclusive(&g_0000000141E07690);
}
