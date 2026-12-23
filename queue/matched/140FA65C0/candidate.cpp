#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;      // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags); // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140FA65C0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140FA65C0
{
    Shared_0000000140FA65C0* pShared;
};

struct RefHolder_140FA65C0
{
    ~RefHolder_140FA65C0()
    {
        Shared_0000000140FA65C0* pOld = pShared;
        if (pOld && ((*(std::atomic<int>*)(&pOld->nRefs))--) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
    Shared_0000000140FA65C0* pShared;
};

struct Owner_140FA7000_140FA65C0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual RefHolder_140FA65C0 GetValue();   // 0x90
    char _unk0x008[0x238 - 0x8];
    char pTarget[0x08]; // +0x238
};

void sub_00000001407EC940();   // 0x00000001407EC940
struct RefHolder_140FA7170;
struct SharedRef_0000000140614050;
SharedRef_0000000140614050* sub_0000000140FA80C0(SharedRef_0000000140614050* pMember, SharedRef_0000000140614050* pValue);   // 0x0000000140FA80C0
void sub_0000000140FA7D20(Owner_140FA7000_140FA65C0* pOwner);                    // 0x0000000140FA7D20
// iblis: differs this unit only sees the part of the type it uses

// Stores the owner's current value at +0x238, then finishes the update.
// 0x0000000140FA65C0
bool sub_0000000140FA65C0(Owner_140FA7000_140FA65C0* pOwner)
{
    {
        sub_0000000140FA80C0((SharedRef_0000000140614050*)pOwner->pTarget, (SharedRef_0000000140614050*)((RefHolder_140FA7170*)&static_cast<const RefHolder_140FA65C0&>(pOwner->GetValue())));
    }
    sub_0000000140FA7D20(pOwner);
    ((void (*)(void*))sub_00000001407EC940)(pOwner);
    return true;
}
