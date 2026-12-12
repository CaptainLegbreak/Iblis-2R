// Calls the function pointer at +0x08 with the pointer the second argument refers to.

struct sub_00000001400A8560_Object
{
    char unk0x00[0x8];
    void (*pfnCallback)(void* pValue);   // +0x08
};

// 0x00000001400A8560
void sub_00000001400A8560(sub_00000001400A8560_Object* pObject, void* const& pValue)
{
    return pObject->pfnCallback(pValue);
}
