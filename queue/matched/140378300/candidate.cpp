// Calls the function pointer at +0x18 with the pointer at +0x10.

struct sub_0000000140378300_Object
{
    char unk0x00[0x10];
    void* pContext;                 // +0x10
    void (*pfnCallback)(void* pContext);   // +0x18
};

// 0x0000000140378300
void sub_0000000140378300(sub_0000000140378300_Object* pObject)
{
    return pObject->pfnCallback(pObject->pContext);
}
