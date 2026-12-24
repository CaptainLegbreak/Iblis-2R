#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140F22290
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140F22290
{
    Shared_0000000140F22290* pShared;
};

struct RefHolder_140F22290
{
    ~RefHolder_140F22290()
    {
        Shared_0000000140F22290* pOld = pShared;
        if (pOld && ((*(std::atomic<int>*)(&pOld->nRefs))--) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
    Shared_0000000140F22290* pShared;
};

struct Owner_140F22CD0_140F22290
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual RefHolder_140F22290 GetValue();   // 0x90
    char _unk0x008[0x238 - 0x8];
    char pTarget[0x08]; // +0x238
};

void sub_000000014077B820();   // 0x000000014077B820
struct RefHolder_140F22E40;
struct SharedRef_00000001405A5060;
SharedRef_00000001405A5060* sub_0000000140F23D90(SharedRef_00000001405A5060* pMember, SharedRef_00000001405A5060* pValue);   // 0x0000000140F23D90
void sub_0000000140F239F0(Owner_140F22CD0_140F22290* pOwner);                    // 0x0000000140F239F0
// iblis: differs this unit only sees the part of the type it uses

// Stores the owner's current value at +0x238, then finishes the update.
// 0x0000000140F22290
bool sub_0000000140F22290(Owner_140F22CD0_140F22290* pOwner)
{
    {
        sub_0000000140F23D90((SharedRef_00000001405A5060*)pOwner->pTarget, (SharedRef_00000001405A5060*)((RefHolder_140F22E40*)&static_cast<const RefHolder_140F22290&>(pOwner->GetValue())));
    }
    sub_0000000140F239F0(pOwner);
    ((void (*)(void*))sub_000000014077B820)(pOwner);
    return true;
}
