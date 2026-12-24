#include "D2R/Allocator.h"
struct sub_000000014074A1C0_Msg;
sub_000000014074A1C0_Msg* sub_000000014074A1C0(sub_000000014074A1C0_Msg* m);   // 0x000000014074A1C0

struct Owner_1407137D0
{
    char _unk0x00[0x10];
    unsigned int dwFlags;                   // 0x10
    char _unk0x14[0x34];
    sub_000000014074A1C0_Msg* pObject;   // 0x48
};

// Sets flag 0x40, creates the 0x70-byte object at +0x48 when there is none yet, and returns it.
// 0x00000001407137D0
sub_000000014074A1C0_Msg* sub_00000001407137D0(Owner_1407137D0* pOwner)
{
    pOwner->dwFlags |= 0x40;
    if (!pOwner->pObject)
    {
        void* pMemory = GetAllocator()->Allocate(0x70, 0x10);
        pOwner->pObject = pMemory ? sub_000000014074A1C0((sub_000000014074A1C0_Msg*)pMemory) : nullptr;
    }
    return pOwner->pObject;
}
