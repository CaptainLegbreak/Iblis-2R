// D2R-only: fills the target from the source's block at +0x50CD30 and reports whether it got a value. Written from
// the disassembly.

struct Unk_1413F6FB0_Target
{
    char _unk0x000[0x238];
    void* pValue;                                      // +0x238
};

struct Unk_1413F6FB0_Source
{
    char _unk0x000000[0x50CD30];
    char tBlock[8];                                    // +0x50CD30
};

void sub_00000001413F5AD0(Unk_1413F6FB0_Target* pTarget, void* pBlock);   // 0x00000001413F5AD0

// 0x00000001413F6FB0
bool sub_00000001413F6FB0(Unk_1413F6FB0_Source* pSource, Unk_1413F6FB0_Target* pTarget)
{
    sub_00000001413F5AD0(pTarget, pSource->tBlock);
    return pTarget->pValue != nullptr;
}
