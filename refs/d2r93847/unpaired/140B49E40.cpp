// Releases the object at +0x08 through 0x140A3BEB0 (as the exit-time releases do) and clears it with the count at
// +0x14. Written from the disassembly.

struct sub_0000000140B49E40_Self
{
    char _unk0x00[0x8];
    void* pObject;                                   // +0x08
    char _unk0x10[0x4];
    int nCount;                                      // +0x14
};

void sub_0000000140A3BEB0(void* pObject, int nValue, unsigned int nFlags);   // 0x0000000140A3BEB0

// 0x0000000140B49E40
void sub_0000000140B49E40(sub_0000000140B49E40_Self* pSelf)
{
    if (pSelf->pObject)
    {
        sub_0000000140A3BEB0(pSelf->pObject, 0, 0);
    }

    pSelf->pObject = nullptr;
    pSelf->nCount = 0;
}
