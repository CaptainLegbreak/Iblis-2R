typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_1409345E0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// Frees an owned block and clears the pointer to it.
inline void FreeAndClear_1409345E0(void*& pData)
{
    if (pData)
    {
        FreeMemory_1409345E0(pData);
        pData = nullptr;
    }
}

struct Object_1409345E0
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

extern const char g_000000014175DC10[];   // 0x000000014175DC10
void sub_0000000140934F90(void* pObject);   // 0x0000000140934F90
struct Array_14093F940;
void sub_000000014093F940(Array_14093F940* pArray);   // 0x000000014093F940

// Destructor: closes the object, then frees its four blocks (last first, clearing the pointers) and the array at 0x38.
// 0x00000001409345E0
void sub_00000001409345E0(Object_1409345E0* pObject)
{
    pObject->pVtbl = g_000000014175DC10;
    sub_0000000140934F90(pObject);
    FreeAndClear_1409345E0(pObject->pFourth);
    FreeAndClear_1409345E0(pObject->pThird);
    FreeAndClear_1409345E0(pObject->pSecond);
    sub_000000014093F940(reinterpret_cast<Array_14093F940*>(pObject->aArray));
    FreeAndClear_1409345E0(pObject->pFirst);
}
