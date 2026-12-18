// D2R-only: releases the object at +0x70 and clears the field. Written from the disassembly.

struct Unk_140A98020
{
    char _unk0x00[0x70];
    void* pObject;                                   // +0x70
};

void sub_0000000140A3BEB0(void* pObject, int nValue, unsigned int nFlags);   // 0x0000000140A3BEB0

// 0x0000000140A98020
void sub_0000000140A98020(Unk_140A98020* pThis)
{
    if (pThis->pObject)
    {
        sub_0000000140A3BEB0(pThis->pObject, 0, 0);
        pThis->pObject = nullptr;
    }
}
