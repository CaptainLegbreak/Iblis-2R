typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_140F501B0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// Frees an owned block and clears the pointer to it.
inline void FreeAndClear_140F501B0(void*& pData)
{
    if (pData)
    {
        FreeMemory_140F501B0(pData);
        pData = nullptr;
    }
}

struct Object_140F501B0
{
    char pad00[0x18];
    void* pFirst;                           // 0x18
    char pad20[8];
    void* pSecond;                          // 0x28
    char pad30[0x18];
    void* pThird;                           // 0x48
    char pad50[8];
    void* pFourth;                          // 0x58
};

// Frees the four owned blocks, last first, and clears their pointers.
// 0x0000000140F501B0
void sub_0000000140F501B0(Object_140F501B0* pObject)
{
    FreeAndClear_140F501B0(pObject->pFourth);
    FreeAndClear_140F501B0(pObject->pThird);
    FreeAndClear_140F501B0(pObject->pSecond);
    FreeAndClear_140F501B0(pObject->pFirst);
}
