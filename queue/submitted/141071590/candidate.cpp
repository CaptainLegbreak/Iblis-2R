typedef int (*Invoke_141071590)(void* pContext);

struct Callback_141071590
{
    void* pReserved;                        // 0x00
    Invoke_141071590 pfnInvoke;                     // 0x08
    void* pReserved10;                      // 0x10
    void* pContext;                         // 0x18
};

// 0x0000000141071590
int sub_0000000141071590(Callback_141071590* pCallback)
{
    Invoke_141071590 pfnInvoke = pCallback->pfnInvoke;
    void* pContext = pCallback->pContext;
    return pfnInvoke(pContext);
}
