// Calls the function pointer at +0x08 with the pointer at +0x10.

struct sub_0000000140B30910_Object
{
    char unk0x00[0x8];
    void (*pfnCallback)(void* pContext);   // +0x08
    void* pContext;                 // +0x10
};

// 0x0000000140B30910
void sub_0000000140B30910(sub_0000000140B30910_Object* pObject)
{
    return pObject->pfnCallback(pObject->pContext);
}
