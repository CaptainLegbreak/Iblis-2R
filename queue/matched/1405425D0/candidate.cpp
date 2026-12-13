struct sub_00000001405425D0_Owner
{
    char aUnk00[0x90];
    void (*pfnNotify)(void* pResult);   // 0x90
};

struct sub_00000001405425D0_Object
{
    void* (*pfnHandler)(int nCode, sub_00000001405425D0_Object* pThis, void* pData);   // 0x00
    char aUnk08[0x18];
    sub_00000001405425D0_Owner* pOwner;   // 0x20
};

// 0x00000001405425D0
void* sub_00000001405425D0(sub_00000001405425D0_Object* pObject)
{
    if (pObject->pOwner)
    {
        void (*pfnNotify)(void*) = pObject->pOwner->pfnNotify;
        if (pfnNotify)
        {
            void* (*pfnHandler)(int, sub_00000001405425D0_Object*, void*) = pObject->pfnHandler;
            pfnNotify(pfnHandler(4, pObject, nullptr));
        }
    }
    return pObject->pfnHandler(2, pObject, nullptr);
}
