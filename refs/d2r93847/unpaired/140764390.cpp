// Calls 0x140755F80 with a copy of the pointer at +0x08 and the byte at +0x40 of the record behind the argument.

struct sub_0000000140764390_Record
{
    char _unk0x00[0x40];
    unsigned char nValue;                            // +0x40
};

struct sub_0000000140764390_Object
{
    void* pUnknown;                                  // +0x00
    void* pValue;                                    // +0x08
};

void sub_0000000140755F80(void** ppValue, unsigned char nValue);   // 0x0000000140755F80

// 0x0000000140764390
void sub_0000000140764390(sub_0000000140764390_Object* pObject, sub_0000000140764390_Record** ppRecord)
{
    void* pValue = pObject->pValue;
    sub_0000000140755F80(&pValue, (*ppRecord)->nValue);
}
