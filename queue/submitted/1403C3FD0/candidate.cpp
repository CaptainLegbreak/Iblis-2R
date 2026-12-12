// Calls the function pointer at +0x18 with the pointer at +0x10.

struct sub_00000001403C3FD0_Object
{
    char unk0x00[0x10];
    void* pContext;                 // +0x10
    void (*pfnCallback)(void* pContext);   // +0x18
};

// 0x00000001403C3FD0
void sub_00000001403C3FD0(sub_00000001403C3FD0_Object* pObject)
{
    return pObject->pfnCallback(pObject->pContext);
}
