struct sub_0000000140C79020_Handler
{
    virtual void Unknown00() = 0;
    virtual void Invoke(void** ppArgument) = 0;
};

union sub_0000000140C79020_HandlerSlot
{
    unsigned char nLow;
    unsigned long long nTagged;   // bit 0 set: a heap handler; clear: the handler is stored here
};

struct sub_0000000140C79020_Object
{
    unsigned char aUnknown00[0xB0];
    sub_0000000140C79020_HandlerSlot handler;
};

inline sub_0000000140C79020_Handler* sub_0000000140C79020_GetHandler(sub_0000000140C79020_HandlerSlot* pSlot)
{
    if ((pSlot->nLow & 1) != 0)
    {
        return reinterpret_cast<sub_0000000140C79020_Handler*>(pSlot->nTagged & ~1ULL);
    }
    return reinterpret_cast<sub_0000000140C79020_Handler*>(pSlot);
}

// 0x0000000140C79020
void sub_0000000140C79020(sub_0000000140C79020_Object* pObject, void* pArgument)
{
    if (sub_0000000140C79020_GetHandler(&pObject->handler) != nullptr)
    {
        void* pCopy = pArgument;
        sub_0000000140C79020_GetHandler(&pObject->handler)->Invoke(&pCopy);
    }
}
