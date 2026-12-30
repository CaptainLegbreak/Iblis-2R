extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// The reference counts of a shared object.
class __declspec(novtable) RefCount_1404DD490
{
public:
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    bool DropUse()
    {
        const int nLeft = _InterlockedExchangeAdd(&nUses, -1);
        return nLeft - 1 == 0;
    }
    void Release()
    {
        if (DropUse())
        {
            Destroy();
            const int nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
// The library that is set up here: takes the memory functions, then starts.
class __declspec(novtable) Library_140CD29C0
{
public:
    virtual void V00() = 0;
    virtual void SetMemoryFunctions(void* (*pfnAllocate)(int), void* (*pfnReallocate)(void*, int), void (*pfnFree)(void*)) = 0;
    virtual void V10() = 0;
    virtual void V18() = 0;
    virtual bool Start() = 0;
};
class LibraryBody_140CD29C0;
template <class T> struct Shared_140CD29C0
{
    T* pObject;                             // 0x00
    RefCount_1404DD490* pRep;               // 0x08

    Shared_140CD29C0() : pObject(nullptr), pRep(nullptr) {}
    Shared_140CD29C0(Shared_140CD29C0&& o) : pObject(o.pObject), pRep(o.pRep)
    {
        o.pObject = nullptr;
        o.pRep = nullptr;
    }
    template <class U> Shared_140CD29C0(Shared_140CD29C0<U>&& o) : pObject((T*)o.pObject), pRep(o.pRep)
    {
        o.pObject = nullptr;
        o.pRep = nullptr;
    }
    ~Shared_140CD29C0()
    {
        RefCount_1404DD490* const p = pRep;
        if (p)
            p->Release();
    }
    void Swap(Shared_140CD29C0& o)
    {
        T* const p = pObject;
        pObject = o.pObject;
        o.pObject = p;
        RefCount_1404DD490* const c = pRep;
        pRep = o.pRep;
        o.pRep = c;
    }
    Shared_140CD29C0& operator=(Shared_140CD29C0&& o)
    {
        RefCount_1404DD490* const pOld = pRep; pObject = o.pObject; pRep = o.pRep; o.pObject = nullptr; o.pRep = nullptr; if (pOld) pOld->Release();
        return *this;
    }
    T* operator->() const { return pObject; }
    void Reset()
    {
        Shared_140CD29C0 t;
        Swap(t);
    }
};
struct State_140CD29C0
{
    bool bReady;                            // 0x00
    int nState;                             // 0x04
    Shared_140CD29C0<Library_140CD29C0> tLibrary;              // 0x08
};

void* sub_00000001405DB4C0(int nId);   // 0x00000001405DB4C0
void* sub_00000001405DB510(void* pKey, int nValue);   // 0x00000001405DB510
void sub_00000001405DB530(void* pEntry);   // 0x00000001405DB530
Shared_140CD29C0<LibraryBody_140CD29C0> sub_0000000140CD2BA0();   // 0x0000000140CD2BA0

// Makes the library, gives it the game's memory functions and starts it; keeps it only when it started.
// 0x0000000140CD29C0
bool sub_0000000140CD29C0(State_140CD29C0* pState)
{
    pState->bReady = false;
    pState->tLibrary.Reset();
    Shared_140CD29C0<Library_140CD29C0> tNew(sub_0000000140CD2BA0());
    tNew.pObject->SetMemoryFunctions(sub_00000001405DB4C0, sub_00000001405DB510, sub_00000001405DB530);
    const bool bStarted = tNew.pObject->Start();
    if (bStarted)
    {
        pState->tLibrary = static_cast<Shared_140CD29C0<Library_140CD29C0>&&>(tNew);
        pState->nState = 2;
        pState->bReady = true;
    }
    return bStarted;
}
