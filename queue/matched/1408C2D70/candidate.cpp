typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_1408C2D70(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// Frees an owned block and clears the pointer to it.
inline void FreeAndClear_1408C2D70(void*& pData)
{
    if (pData)
    {
        FreeMemory_1408C2D70(pData);
        pData = nullptr;
    }
}

struct Object_1408C2D70
{
    const void* pVtbl;                      // 0x00
    char pad08[0x20];
    void* pFirst;                           // 0x28
    char pad30[8];
    char aArray[0x10];                      // 0x38
    void* pSecond;                          // 0x48
    char pad50[0x10];
    void* pThird;                           // 0x60
    char pad68[8];
    void* pFourth;                          // 0x70
};

extern const char g_0000000141670E78[];   // 0x0000000141670E78
void sub_00000001408C3720(void* pObject);   // 0x00000001408C3720
struct Array_1408CE0D0;
void sub_00000001408CE0D0(Array_1408CE0D0* pArray);   // 0x00000001408CE0D0

// Destructor: closes the object, then frees its four blocks (last first, clearing the pointers) and the array at 0x38.
// 0x00000001408C2D70
void sub_00000001408C2D70(Object_1408C2D70* pObject)
{
    pObject->pVtbl = g_0000000141670E78;
    sub_00000001408C3720(pObject);
    FreeAndClear_1408C2D70(pObject->pFourth);
    FreeAndClear_1408C2D70(pObject->pThird);
    FreeAndClear_1408C2D70(pObject->pSecond);
    sub_00000001408CE0D0(reinterpret_cast<Array_1408CE0D0*>(pObject->aArray));
    FreeAndClear_1408C2D70(pObject->pFirst);
}
