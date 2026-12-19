#include "D2R/Allocator.h"
struct sub_00000001411976D0_Msg;
sub_00000001411976D0_Msg* sub_00000001411976D0(sub_00000001411976D0_Msg* pMemory);   // 0x00000001411976D0

struct Owner_140C0C470
{
    char pad00[0x10];
    unsigned int nFlags;           // 0x10
    char pad14[0x0C];
    sub_00000001411976D0_Msg* pChild;   // 0x20
};

// Marks the owner (flag 2) and returns its 0x60-byte message, creating it on first use.
// 0x0000000140C0C470
sub_00000001411976D0_Msg* sub_0000000140C0C470(Owner_140C0C470* pOwner)
{
    pOwner->nFlags |= 2;
    if (!pOwner->pChild)
    {
        void* pMemory = GetAllocator()->Allocate(0x60, 0x10);
        pOwner->pChild = pMemory ? sub_00000001411976D0((sub_00000001411976D0_Msg*)pMemory) : 0;
    }
    return pOwner->pChild;
}
