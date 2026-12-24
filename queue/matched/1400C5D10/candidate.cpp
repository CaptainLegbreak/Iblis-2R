// Calls the function pointer at +0x08 with the pointer at +0x18.

struct sub_00000001400C5D10_Object
{
    char unk0x00[0x8];
    void (*pfnCallback)(void* pContext);   // +0x08
    char unk0x10[0x8];
    void* pContext;                 // +0x18
};

// 0x00000001400C5D10
void sub_00000001400C5D10(sub_00000001400C5D10_Object* pObject)
{
    return pObject->pfnCallback(pObject->pContext);
}
