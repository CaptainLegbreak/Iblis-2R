// Frees the two buffers at +0x00 and +0x08 (0x1412DF008) and clears them and the count at +0x10. Written from the
// disassembly.

struct sub_0000000141612AE0_Object
{
    void* p00;                                       // +0x00
    void* p08;                                       // +0x08
    int n10;                                         // +0x10
};

void sub_00000001412DF008(void* pMemory);   // 0x00000001412DF008

// 0x0000000141612AE0
void sub_0000000141612AE0(sub_0000000141612AE0_Object* pObject)
{
    if (pObject->p00)
    {
        sub_00000001412DF008(pObject->p00);
    }
    if (pObject->p08)
    {
        sub_00000001412DF008(pObject->p08);
    }
    pObject->p00 = nullptr;
    pObject->p08 = nullptr;
    pObject->n10 = 0;
}
