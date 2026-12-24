struct _RTL_CRITICAL_SECTION { char a[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Owner_1407ADA40;

struct Shared_1407ADA40
{
    virtual void DeletingDestructor(unsigned int nFlags);
    Owner_1407ADA40* pOwner;     // +0x08
    char pad10[8];
    int nRefs;                   // +0x18

    void AddRef() { ++nRefs; }
    void Release()
    {
        --nRefs;
        if (nRefs <= 0)
            DeletingDestructor(1);
    }
};

struct Owner_1407ADA40
{
    char pad000[0x28];
    Shared_1407ADA40* pShared;            // +0x28
    char pad030[0x218];
    _RTL_CRITICAL_SECTION tSection;       // +0x248
};

// Replaces the owner's shared object under its lock: releases the old one and takes a reference on the new one.
// 0x00000001407ADA40
void sub_00000001407ADA40(Owner_1407ADA40* pOwner, Shared_1407ADA40* pShared)
{
    EnterCriticalSection(&pOwner->tSection);
    if (pOwner->pShared)
        pOwner->pShared->Release();
    pOwner->pShared = pShared;
    pShared->pOwner = pOwner;
    pOwner->pShared->AddRef();
    LeaveCriticalSection(&pOwner->tSection);
}
