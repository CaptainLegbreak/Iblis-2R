// Calls the function pointer at +0x08 with the pointer the second argument refers to.

struct sub_0000000140097980_Object
{
    char unk0x00[0x8];
    void (*pfnCallback)(void* pValue);   // +0x08
};

// 0x0000000140097980
void sub_0000000140097980(sub_0000000140097980_Object* pObject, void* const& pValue)
{
    return pObject->pfnCallback(pValue);
}
