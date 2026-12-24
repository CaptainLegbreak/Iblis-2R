#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedDecrement)

// Shared-pointer control block: uses at +8, weak refs at +0xC.
struct RefCount_1407EE3D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    unsigned long nUses;  // 0x08
    unsigned long nWeaks; // 0x0C
};

struct Object_1407EE3D0
{
    char unk0x000[0x28];
    char tMember; // 0x28
    char unk0x029[0xF0 - 0x29];
    void* pF0; // 0xF0
    char unk0x0F8[0x8];
    RefCount_1407EE3D0* pRep; // 0x100
};

struct sub_00000001409198E0Strc;
void sub_00000001409198E0(sub_00000001409198E0Strc* pObject);   // 0x00000001409198E0
struct Object_0000000140930360;
void sub_00000001407E4890(Object_0000000140930360* pMember);   // 0x00000001407E4890

// 0x00000001407EE3D0
void sub_00000001407EE3D0(Object_1407EE3D0* pObject)
{
    RefCount_1407EE3D0* pRep = pObject->pRep;
    if (pRep)
    {
        if (((*(std::atomic<int>*)(reinterpret_cast<volatile long*>(&pRep->nUses))).fetch_sub(1) - 1) == 0)
        {
            pRep->Destroy();
            if (((*(std::atomic<int>*)(reinterpret_cast<volatile long*>(&pRep->nWeaks))).fetch_sub(1) - 1) == 0)
                pRep->DeleteThis();
        }
    }
    if (pObject->pF0)
        sub_00000001409198E0((sub_00000001409198E0Strc*)pObject->pF0);
    sub_00000001407E4890((Object_0000000140930360*)&pObject->tMember);
}
