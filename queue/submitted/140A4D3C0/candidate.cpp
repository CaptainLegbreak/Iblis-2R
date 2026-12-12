// Copies the 16-byte value at +0x80 to the output.

struct sub_0000000140A4D3C0_Value
{
    void* pFirst;                   // +0x00
    void* pSecond;                  // +0x08
};

struct sub_0000000140A4D3C0_Object
{
    char unk0x00[0x80];
    sub_0000000140A4D3C0_Value value;   // +0x80
};

// 0x0000000140A4D3C0
void sub_0000000140A4D3C0(const sub_0000000140A4D3C0_Object* pObject, sub_0000000140A4D3C0_Value* pOut)
{
    *pOut = pObject->value;
}
