extern void* g_00000001417195A0[];   // 0x00000001417195A0

struct Object_0000000141338450
{
    void** pVtable;
    char* pText;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    void* pFirst;
    void* pSecond;
    void* pThird;
    int nValue;
};

// 0x0000000141338450
Object_0000000141338450* sub_0000000141338450(Object_0000000141338450* pObject)
{
    pObject->pVtable = g_00000001417195A0;
    pObject->nSize = 0;
    pObject->pText = pObject->aBuffer;
    pObject->nCapacity = 0x800000000000000Full;
    pObject->pText[0] = 0;
    pObject->pSecond = nullptr;
    pObject->pThird = nullptr;
    pObject->nValue = 0;
    pObject->pFirst = nullptr;
    return pObject;
}
