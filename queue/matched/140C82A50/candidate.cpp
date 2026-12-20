#include "D2R/Allocator.h"
struct sub_000000014074A1C0_Msg;
sub_000000014074A1C0_Msg* sub_000000014074A1C0(sub_000000014074A1C0_Msg* m);   // 0x000000014074A1C0

struct Message_140C82A50
{
    char unk0x00[0x10];
    unsigned int aHasBits[1];               // 0x10
    char unk0x14[0x80 - 0x14];
    sub_000000014074A1C0_Msg* pChild;       // 0x80
};

// Protobuf mutable getter: marks field bit 11 present and creates the child message on first use.
// 0x0000000140C82A50
sub_000000014074A1C0_Msg* sub_0000000140C82A50(Message_140C82A50* pThis)
{
    pThis->aHasBits[0] |= 0x800;
    if (!pThis->pChild)
    {
        void* pMemory = GetAllocator()->Allocate(0x70, 16);
        pThis->pChild = pMemory ? sub_000000014074A1C0((sub_000000014074A1C0_Msg*)pMemory) : nullptr;
    }
    return pThis->pChild;
}
