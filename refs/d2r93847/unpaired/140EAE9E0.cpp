// Calls 0x140EAB480 with a copy of the 16-byte value at +0x08 and the byte at +0x40 of the record behind the argument.

struct sub_0000000140EAE9E0_Value
{
    long long nFirst;                                // +0x00
    long long nSecond;                               // +0x08

    sub_0000000140EAE9E0_Value(const sub_0000000140EAE9E0_Value& tOther) = default;
    sub_0000000140EAE9E0_Value() {}
};

struct sub_0000000140EAE9E0_Record
{
    char _unk0x00[0x40];
    unsigned char nValue;                            // +0x40
};

struct sub_0000000140EAE9E0_Object
{
    void* pUnknown;                                  // +0x00
    sub_0000000140EAE9E0_Value tValue;                      // +0x08
};

void sub_0000000140EAB480(sub_0000000140EAE9E0_Value* pValue, unsigned char nValue);   // 0x0000000140EAB480

// 0x0000000140EAE9E0
void sub_0000000140EAE9E0(sub_0000000140EAE9E0_Object* pObject, sub_0000000140EAE9E0_Record** ppRecord)
{
    sub_0000000140EAE9E0_Value tValue = pObject->tValue;
    sub_0000000140EAB480(&tValue, (*ppRecord)->nValue);
}
