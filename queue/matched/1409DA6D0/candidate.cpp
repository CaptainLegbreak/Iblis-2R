// Copies the 16-byte value at +0x80 to the output.

struct sub_00000001409DA6D0_Value
{
    void* pFirst;                   // +0x00
    void* pSecond;                  // +0x08
};

struct sub_00000001409DA6D0_Object
{
    char unk0x00[0x80];
    sub_00000001409DA6D0_Value value;   // +0x80
};

// 0x00000001409DA6D0
void sub_00000001409DA6D0(const sub_00000001409DA6D0_Object* pObject, sub_00000001409DA6D0_Value* pOut)
{
    *pOut = pObject->value;
}
