// Calls 0x140F18BC0 with a copy of the 16-byte value at +0x08 and the byte at +0x40 of the record behind the argument.

struct sub_0000000140F197F0_Value
{
    long long nFirst;                                // +0x00
    long long nSecond;                               // +0x08

    sub_0000000140F197F0_Value(const sub_0000000140F197F0_Value& tOther) = default;
    sub_0000000140F197F0_Value() {}
};

struct sub_0000000140F197F0_Record
{
    char _unk0x00[0x40];
    unsigned char nValue;                            // +0x40
};

struct sub_0000000140F197F0_Object
{
    void* pUnknown;                                  // +0x00
    sub_0000000140F197F0_Value tValue;                      // +0x08
};

void sub_0000000140F18BC0(sub_0000000140F197F0_Value* pValue, unsigned char nValue);   // 0x0000000140F18BC0

// 0x0000000140F197F0
void sub_0000000140F197F0(sub_0000000140F197F0_Object* pObject, sub_0000000140F197F0_Record** ppRecord)
{
    sub_0000000140F197F0_Value tValue = pObject->tValue;
    sub_0000000140F18BC0(&tValue, (*ppRecord)->nValue);
}
