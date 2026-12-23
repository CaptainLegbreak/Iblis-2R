#include "D2R/Allocator.h"
extern const char g_00000001417A55B0[];   // 0x00000001417A55B0

struct SubMessage_14120B5B0
{
    const void* pVtbl;   // 0x00
    void* p08;
    void* p10;
    void* p18;

    SubMessage_14120B5B0()
        : pVtbl(g_00000001417A55B0), p08(0), p10(0), p18(0)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Message_14120B5B0
{
    void* pVtbl;                            // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned char pad14[0x20 - 0x14];
    SubMessage_14120B5B0* pSub;             // 0x20
};

// Generated mutable_ accessor: marks the field present and creates the sub-message on first use.
// 0x0000000140D71070
SubMessage_14120B5B0* sub_0000000140D71070(Message_14120B5B0* pThis)
{
    pThis->nHasBits |= 2;
    if (pThis->pSub == 0)
        pThis->pSub = new SubMessage_14120B5B0;
    return pThis->pSub;
}
