struct sub_0000000141303640_Callable
{
    virtual void Unk00();
    virtual void Invoke(void** ppContext, unsigned char* pValue, void* pArg);  // 0x08
};

struct sub_0000000141303640_Function
{
    void* pStorage;                         // 0x00: heap object with bit 0 set, or the inline object

    sub_0000000141303640_Callable* getObject()
    {
        if (*reinterpret_cast<const unsigned char*>(this) & 1)
        {
            return reinterpret_cast<sub_0000000141303640_Callable*>(reinterpret_cast<unsigned long long>(pStorage) & ~1ull);
        }
        return reinterpret_cast<sub_0000000141303640_Callable*>(this);
    }
};

struct sub_0000000141303640_Owner
{
    void* pUnk00;                           // 0x00
    sub_0000000141303640_Function tFunction;// 0x08
    char pad0x10[0x20];
    void* pContext;                         // 0x30
};

// 0x0000000141303640
void sub_0000000141303640(sub_0000000141303640_Owner* pThis, const unsigned char* pValue, void* pArg)
{
    unsigned char nValue = *pValue;
    void* pContext = pThis->pContext;
    pThis->tFunction.getObject()->Invoke(&pContext, &nValue, pArg);
}
