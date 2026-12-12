// Calls the function pointer at +0x08 with the output and the third argument, and returns the output.

struct sub_0000000140088BB0_Object
{
    char unk0x00[0x8];
    void (*pfnCallback)(void* pOut, void* pArgument);   // +0x08
};

// 0x0000000140088BB0
void* sub_0000000140088BB0(sub_0000000140088BB0_Object* pObject, void* pOut, void* pArgument)
{
    pObject->pfnCallback(pOut, pArgument);
    return pOut;
}
