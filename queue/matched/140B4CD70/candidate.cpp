// Runs a one-shot callback: takes it from the object (clearing it) and calls it with the object's context and itself.

struct sub_0000000140B4CD70_Callback;

typedef void (*sub_0000000140B4CD70_Function)(void* pContext, sub_0000000140B4CD70_Callback* pCallback);

struct sub_0000000140B4CD70_Callback
{
    void* pUnk0x00;                                  // +0x00
    sub_0000000140B4CD70_Function pfnCall;           // +0x08
    void* pContext;                                  // +0x10
};

// std::exchange(pfn, nullptr), inlined.
inline sub_0000000140B4CD70_Function TakeFunction(sub_0000000140B4CD70_Function& pfnSlot)
{
    sub_0000000140B4CD70_Function pfnOld = pfnSlot;
    pfnSlot = nullptr;
    return pfnOld;
}

// 0x0000000140B4CD70
int sub_0000000140B4CD70(sub_0000000140B4CD70_Callback* pCallback)
{
    void* pContext = pCallback->pContext;
    sub_0000000140B4CD70_Function pfnCall = TakeFunction(pCallback->pfnCall);
    pfnCall(pContext, pCallback);
    return 0;
}
