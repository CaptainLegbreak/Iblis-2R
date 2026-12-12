// Calls the callback with the pointers at +0x00 and +0x10.

struct sub_00000001408B6BA0_Object
{
    void* pFirst;                   // +0x00
    char unk0x08[0x8];
    void* pSecond;                  // +0x10
};

// 0x00000001408B6BA0
void sub_00000001408B6BA0(sub_00000001408B6BA0_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*))
{
    return pfnCallback(pObject->pFirst, pObject->pSecond);
}
