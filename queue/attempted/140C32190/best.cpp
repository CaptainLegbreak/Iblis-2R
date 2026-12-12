// Calls the function stored at +0x08 with the pointer at +0x10.

struct sub_0000000140C32190_Object
{
    char unk0x00[0x8];
    void (*pfnCallback)(void* pContext);   // +0x08
    void* pContext;                 // +0x10
};

// 0x0000000140C32190
void sub_0000000140C32190(const sub_0000000140C32190_Object& object)
{
    return object.pfnCallback(object.pContext);
}
