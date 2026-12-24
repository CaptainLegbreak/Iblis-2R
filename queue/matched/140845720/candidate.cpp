// Calls the callback with the pointers at +0x00 and +0x10.

struct sub_0000000140845720_Object
{
    void* pFirst;                   // +0x00
    char unk0x08[0x8];
    void* pSecond;                  // +0x10
};

// 0x0000000140845720
void sub_0000000140845720(sub_0000000140845720_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*))
{
    return pfnCallback(pObject->pFirst, pObject->pSecond);
}
