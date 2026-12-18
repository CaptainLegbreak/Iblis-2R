// D2R-only: whether the owned granny object's value is exactly zero. Written from the disassembly.

struct Unk_140EF1A30
{
    void* pVtable;   // +0x00
    void* pObject;   // +0x08
};

float sub_0000000141615AF0(void* pObject);   // 0x0000000141615AF0

// 0x0000000140EF1A30
bool sub_0000000140EF1A30(Unk_140EF1A30* pThis)
{
    return pThis->pObject && sub_0000000141615AF0(pThis->pObject) == 0.0f;
}
