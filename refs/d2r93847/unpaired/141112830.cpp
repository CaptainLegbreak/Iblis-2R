// D2R-only: forwards to the owned object, adding the value at +0x34. Written from the disassembly.

struct Unk_141112830
{
    void* pObject;                                   // +0x00
    char _unk0x08[0x2C];
    int nValue;                                      // +0x34
};

void* sub_00000001411123F0(void* pObject, void* a2, void* a3, void* a4, int a5, int nValue, void* a7);   // 0x00000001411123F0

// 0x0000000141112830
void* sub_0000000141112830(Unk_141112830* pThis, void* a2, void* a3, void* a4, int a5, void* a7)
{
    return sub_00000001411123F0(pThis->pObject, a2, a3, a4, a5, pThis->nValue, a7);
}
