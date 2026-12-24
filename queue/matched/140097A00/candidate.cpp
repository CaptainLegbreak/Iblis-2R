// Calls the function pointer at +0x08 with the value the second argument points to; the original reads the pointer
// through rax at the jump, which a member that the compiler cannot keep in a register gives.

struct sub_0000000140097A00_Object
{
    char unk0x00[0x8];
    void (*pfnCallback)(int nValue);   // +0x08
};

// 0x0000000140097A00
void sub_0000000140097A00(sub_0000000140097A00_Object* pObject, const int& nValue)
{
    return pObject->pfnCallback(nValue);
}
