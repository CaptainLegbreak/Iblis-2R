// Calls the function pointer at +0x08 with the second argument.

struct sub_0000000140088BF0_Object
{
    char unk0x00[0x8];
    void (*pfnCallback)(void* pValue);   // +0x08
};

// 0x0000000140088BF0
void sub_0000000140088BF0(sub_0000000140088BF0_Object* pObject, void* pValue)
{
    return pObject->pfnCallback(pValue);
}
