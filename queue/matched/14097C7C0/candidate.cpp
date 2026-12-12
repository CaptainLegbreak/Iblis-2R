// Copies the 16-byte value at +0x08 to where the output reference points.

struct sub_000000014097C7C0_Value
{
    void* pFirst;                   // +0x00
    void* pSecond;                  // +0x08
};

struct sub_000000014097C7C0_Object
{
    char unk0x00[0x8];
    sub_000000014097C7C0_Value value;   // +0x08
};

// 0x000000014097C7C0
void sub_000000014097C7C0(const sub_000000014097C7C0_Object* pObject, sub_000000014097C7C0_Value* const& rpOut)
{
    *rpOut = pObject->value;
}
