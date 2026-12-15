typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140F0DEA0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Inner_140F0DEA0
{
    int* pData;                 // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nCapacity;     // 0x0C
    void* pAllocator;           // 0x10
};

struct Array_140F0DEA0
{
    Inner_140F0DEA0* pData;     // 0x00
    unsigned int nCount;        // 0x08
};

inline void Destroy_140F0DEA0(int*) {}
inline void Destroy_140F0DEA0(Inner_140F0DEA0* p);

template <class T, class A>
inline void DestroyAll_140F0DEA0(A* pArray)
{
    if (pArray->pData)
    {
        unsigned int nCount = pArray->nCount;
        T* pEnd = pArray->pData + nCount;
        for (int i = -(int)nCount; i < 0; ++i)
            Destroy_140F0DEA0(&pEnd[i]);
        if (pArray->pData)
        {
            Free_140F0DEA0(pArray->pData);
            pArray->pData = nullptr;
        }
    }
}

inline void Destroy_140F0DEA0(Inner_140F0DEA0* p)
{
    DestroyAll_140F0DEA0<int>(p);
}

// Destroys every inner array, then frees the storage.
// 0x0000000140F0DEA0
void sub_0000000140F0DEA0(Array_140F0DEA0* pThis)
{
    DestroyAll_140F0DEA0<Inner_140F0DEA0>(pThis);
}
