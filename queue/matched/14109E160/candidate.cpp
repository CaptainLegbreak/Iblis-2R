typedef void (*Callback_000000014109E160)(void* pContext, void* pFifth, void* pFourth, void* pThird, void* pSecond, void* pFirst);
struct Object_000000014109E160
{
    char pad0[8];
    Callback_000000014109E160 pfnCallback;
    char aFirst[0x28];
    char aSecond[0x28];
    char aThird[0x20];
    char aFourth[0x28];
    char aFifth[0x20];
    void* pContext;
};

// 0x000000014109E160
void sub_000000014109E160(Object_000000014109E160* pObject)
{
    pObject->pfnCallback(pObject->pContext, pObject->aFifth, pObject->aFourth, pObject->aThird, pObject->aSecond, pObject->aFirst);
}
