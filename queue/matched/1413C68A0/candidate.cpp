extern void* g_0000000141806860[];   // 0x0000000141806860

struct Object_00000001413C68A0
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

// 0x00000001413C68A0
Object_00000001413C68A0* sub_00000001413C68A0(Object_00000001413C68A0* pObject)
{
    pObject->pVtable = g_0000000141806860;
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
