// Copies the 16-byte value at +0xA0 to the output.

struct sub_00000001409D8D10_Value
{
    void* pFirst;                   // +0x00
    void* pSecond;                  // +0x08
};

struct sub_00000001409D8D10_Object
{
    char unk0x00[0xA0];
    sub_00000001409D8D10_Value value;   // +0xA0
};

// 0x00000001409D8D10
void sub_00000001409D8D10(const sub_00000001409D8D10_Object* pObject, sub_00000001409D8D10_Value* pOut)
{
    *pOut = pObject->value;
}
