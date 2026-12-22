#include <intrin.h>

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct SRWLOCK { void* Ptr; };
extern SRWLOCK g_0000000141EF68F8;   // 0x0000000141EF68F8

// A shared object's reference counts (std::_Ref_count_base).
struct RefCount_14064C440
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

template <class T> __forceinline void Swap_14064C440(T& a, T& b)
{
    T t = static_cast<T&&>(a);
    a = static_cast<T&&>(b);
    b = static_cast<T&&>(t);
}

// A std::shared_ptr to a sound.
struct Link_14010D650
{
    void* pObject;                          // 0x00
    RefCount_14064C440* pRep;               // 0x08

    __forceinline ~Link_14010D650()
    {
        if (RefCount_14064C440* p = pRep)
            p->Decref();
    }
    __forceinline Link_14010D650(Link_14010D650&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline Link_14010D650() : pObject(nullptr), pRep(nullptr) {}
    __forceinline void Swap(Link_14010D650& tOther)
    {
        Swap_14064C440(pObject, tOther.pObject);
        Swap_14064C440(pRep, tOther.pRep);
    }
    __forceinline Link_14010D650& operator=(Link_14010D650&& tOther)
    {
        Link_14010D650(static_cast<Link_14010D650&&>(tOther)).Swap(*this);
        return *this;
    }
    __forceinline void Reset()
    {
        Link_14010D650().Swap(*this);
    }
};
void sub_000000014064C150(Link_14010D650* pLink);   // 0x000000014064C150

struct Vector_1415B6230
{
    Link_14010D650* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
};
extern Vector_1415B6230 g_0000000141E28FA0;   // 0x0000000141E28FA0

// Stops the sound, takes it out of the list of live sounds (the last one moves into its place) and lets go of it.
// 0x000000014064C440
void sub_000000014064C440(Link_14010D650* pSound)
{
    if (!pSound || !pSound->pObject)
        return;
    sub_000000014064C150(pSound);
    AcquireSRWLockExclusive(&g_0000000141EF68F8);
    Link_14010D650* p = g_0000000141E28FA0.pData;
    Link_14010D650* pEnd = p + g_0000000141E28FA0.nSize;
    for (; p != pEnd; ++p)
        if (p->pObject == pSound->pObject)
            break;
    Link_14010D650* pLast = pEnd - 1;
    if (p != pLast)
        *p = static_cast<Link_14010D650&&>(*pLast);
    --g_0000000141E28FA0.nSize;
    pLast->~Link_14010D650();
    pSound->Reset();
    ReleaseSRWLockExclusive(&g_0000000141EF68F8);
}
