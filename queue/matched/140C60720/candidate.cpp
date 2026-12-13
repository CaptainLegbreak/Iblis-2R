// Calls the function pointer at +0x08 with the pointer at +0x18 and the caller's four other arguments.

typedef void (*sub_0000000140C60720_Callback)(void* pContext, void* pFirst, void* pSecond, void* pThird, void* pFourth);

struct sub_0000000140C60720_Object
{
    char unk0x00[0x8];
    sub_0000000140C60720_Callback pfnCallback;   // +0x08
    char unk0x10[0x8];
    void* pContext;                 // +0x18
};

// 0x0000000140C60720
void sub_0000000140C60720(sub_0000000140C60720_Object* pObject, void* pFirst, void* pSecond, void* pThird, void* pFourth)
{
    return pObject->pfnCallback(pObject->pContext, pFirst, pSecond, pThird, pFourth);
}
