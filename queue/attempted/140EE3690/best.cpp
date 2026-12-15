typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140EE3690(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Element_140EE3690
{
    void* pBuffer;     // 0x00
    char pad08[0x8];

    ~Element_140EE3690()
    {
        if (pBuffer)
        {
            Free_140EE3690(pBuffer);
            pBuffer = nullptr;
        }
    }
};

struct Array_140EE3690
{
    Element_140EE3690* pData;     // 0x00
    unsigned int nCount;        // 0x08

    ~Array_140EE3690()
    {
        if (!pData)
            return;
        unsigned int nCount = this->nCount;
        Element_140EE3690* pEnd = pData + nCount;
        for (int i = -(int)nCount; i < 0; ++i)
            pEnd[i].~Element_140EE3690();
        if (pData)
        {
            Free_140EE3690(pData);
            pData = nullptr;
        }
    }
};

// Destroys every element, then frees the storage.
// 0x0000000140EE3690
void sub_0000000140EE3690(Array_140EE3690* pThis)
{
    pThis->~Array_140EE3690();
}
