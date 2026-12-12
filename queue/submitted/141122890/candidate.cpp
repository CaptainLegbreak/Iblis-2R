typedef void (*Callback_0000000141122890)(void* pContext, void* pFifth, void* pFourth, void* pThird, void* pSecond, void* pFirst);
struct Object_0000000141122890
{
    char pad0[8];
    Callback_0000000141122890 pfnCallback;
    char aFirst[0x28];
    char aSecond[0x28];
    char aThird[0x20];
    char aFourth[0x28];
    char aFifth[0x20];
    void* pContext;
};

// 0x0000000141122890
void sub_0000000141122890(Object_0000000141122890* pObject)
{
    pObject->pfnCallback(pObject->pContext, pObject->aFifth, pObject->aFourth, pObject->aThird, pObject->aSecond, pObject->aFirst);
}
