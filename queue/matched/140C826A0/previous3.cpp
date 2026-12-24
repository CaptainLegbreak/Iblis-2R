#include "D2R/Allocator.h"
// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.

struct sub_000000014073F6D0_Msg;
sub_000000014073F6D0_Msg* sub_000000014073F6D0(sub_000000014073F6D0_Msg* m);   // 0x000000014073F6D0

struct Message_140C826A0
{
    char pad00[0x10];
    unsigned int dwHasBits;                         // 0x10
    char pad14[0x38 - 0x14];
    sub_000000014073F6D0_Msg* pSubMessage;       // 0x38
};

// 0x0000000140C826A0
sub_000000014073F6D0_Msg* sub_0000000140C826A0(Message_140C826A0* pThis)
{
    pThis->dwHasBits |= 0x10;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Allocate(0x58, 0x10);
        pThis->pSubMessage = pMemory ? sub_000000014073F6D0((sub_000000014073F6D0_Msg*)pMemory) : nullptr;
    }
    return pThis->pSubMessage;
}
