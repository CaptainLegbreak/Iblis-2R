// Copies the 16-byte value at +0xA0 to the output.

struct sub_0000000140A4BA00_Value
{
    void* pFirst;                   // +0x00
    void* pSecond;                  // +0x08
};

struct sub_0000000140A4BA00_Object
{
    char unk0x00[0xA0];
    sub_0000000140A4BA00_Value value;   // +0xA0
};

// 0x0000000140A4BA00
void sub_0000000140A4BA00(const sub_0000000140A4BA00_Object* pObject, sub_0000000140A4BA00_Value* pOut)
{
    *pOut = pObject->value;
}
