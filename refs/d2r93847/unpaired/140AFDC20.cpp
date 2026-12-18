// Releases the block at +0x90 (0x140A3BEB0 with 0, 0) and clears it. Written from the disassembly.

void sub_0000000140A3BEB0(void* pObject, int nValue, unsigned int nFlags);   // 0x0000000140A3BEB0

struct sub_0000000140AFDC20_Object
{
    char _unk0x00[0x90];
    void* pBlock;                                    // +0x90
};

// 0x0000000140AFDC20
void sub_0000000140AFDC20(sub_0000000140AFDC20_Object* pObject)
{
    if (pObject->pBlock)
    {
        sub_0000000140A3BEB0(pObject->pBlock, 0, 0);
        pObject->pBlock = nullptr;
    }
}
