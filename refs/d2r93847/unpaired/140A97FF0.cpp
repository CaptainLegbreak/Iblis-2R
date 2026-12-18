// D2R-only: releases the object at +0x78 and clears the field. Written from the disassembly.

struct Unk_140A97FF0
{
    char _unk0x00[0x78];
    void* pObject;                                   // +0x78
};

void sub_0000000140A3BEB0(void* pObject, int nValue, unsigned int nFlags);   // 0x0000000140A3BEB0

// 0x0000000140A97FF0
void sub_0000000140A97FF0(Unk_140A97FF0* pThis)
{
    if (pThis->pObject)
    {
        sub_0000000140A3BEB0(pThis->pObject, 0, 0);
        pThis->pObject = nullptr;
    }
}
