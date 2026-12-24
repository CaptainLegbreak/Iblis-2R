// Calls the function pointer at +0x38 with the pointer at +0x40.

struct sub_0000000140BBE5E0_Object
{
    char unk0x00[0x38];
    void (*pfnCallback)(void* pContext);   // +0x38
    void* pContext;                 // +0x40
};

// 0x0000000140BBE5E0
void sub_0000000140BBE5E0(sub_0000000140BBE5E0_Object* pObject)
{
    return pObject->pfnCallback(pObject->pContext);
}
