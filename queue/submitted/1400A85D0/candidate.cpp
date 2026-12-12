// Calls the function pointer at +0x08 with the value the second argument points to; the original reads the pointer
// through rax at the jump, which a member that the compiler cannot keep in a register gives.

struct sub_00000001400A85D0_Object
{
    char unk0x00[0x8];
    void (*pfnCallback)(int nValue);   // +0x08
};

// 0x00000001400A85D0
void sub_00000001400A85D0(sub_00000001400A85D0_Object* pObject, const int& nValue)
{
    return pObject->pfnCallback(nValue);
}
