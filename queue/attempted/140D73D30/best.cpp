void sub_0000000140748E70(void* pObject);   // 0x0000000140748E70
void sub_0000000140A7D770(void* pElement);

struct Element_140D73D30
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08
};

struct Array_140D73D30
{
    Element_140D73D30* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
};

struct Object_140D73D30
{
    void* pUnk00;                               // 0x00
    Array_140D73D30* pArray;                    // 0x08
    unsigned int nFlags;                        // 0x10
    void* pOwned;                               // 0x18
    void* p20;                                  // 0x20

    void Clear();
};

// 0x0000000140D73D30
void Object_140D73D30::Clear()
{
    if (nFlags & 3)
    {
        if ((nFlags & 1) && pOwned)
            sub_0000000140748E70(pOwned);
        p20 = 0;
    }
    nFlags = 0;
    if (pArray)
    {
        int i = 0;
        unsigned long long n = 0;
        while (n < pArray->nCount)
        {
            sub_0000000140A7D770(&pArray->pData[n]);
            n = ++i;
        }
        pArray->nCount = 0;
    }
}
