// Copies the 16-byte value at +0x08 to where the output reference points.

struct sub_0000000140909DA0_Value
{
    void* pFirst;                   // +0x00
    void* pSecond;                  // +0x08
};

struct sub_0000000140909DA0_Object
{
    char unk0x00[0x8];
    sub_0000000140909DA0_Value value;   // +0x08
};

// 0x0000000140909DA0
void sub_0000000140909DA0(const sub_0000000140909DA0_Object* pObject, sub_0000000140909DA0_Value* const& rpOut)
{
    *rpOut = pObject->value;
}
