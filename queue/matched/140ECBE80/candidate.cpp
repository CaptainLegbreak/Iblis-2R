typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_140ECBE80(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// Frees an owned block and clears the pointer to it.
inline void FreeAndClear_140ECBE80(void*& pData)
{
    if (pData)
    {
        FreeMemory_140ECBE80(pData);
        pData = nullptr;
    }
}

struct Object_140ECBE80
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
// 0x0000000140ECBE80
void sub_0000000140ECBE80(Object_140ECBE80* pObject)
{
    FreeAndClear_140ECBE80(pObject->pFourth);
    FreeAndClear_140ECBE80(pObject->pThird);
    FreeAndClear_140ECBE80(pObject->pSecond);
    FreeAndClear_140ECBE80(pObject->pFirst);
}
