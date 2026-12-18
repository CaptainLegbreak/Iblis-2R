// Releases the held object (+0x10) through 0x141C783A1 when present and returns the value at +0x0C through the
// result. Written from the disassembly.

struct sub_0000000141219B60_Object
{
    char _unk0x00[0xC];
    int n0C;                                         // +0x0C
    void* pHeld;                                     // +0x10
};

void sub_0000000141C783A1(void* pHeld);   // 0x0000000141C783A1

// 0x0000000141219B60
int* sub_0000000141219B60(sub_0000000141219B60_Object* pObject, int* pResult)
{
    if (pObject->pHeld)
        sub_0000000141C783A1(pObject->pHeld);
    *pResult = pObject->n0C;
    return pResult;
}
