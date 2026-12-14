typedef char* va_list;
extern "C" void __cdecl __va_start(va_list*, ...);
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs frees the block it is given, as the verified free helper at 0x140AF0C60 declares it; this caller passes the array data

// A growable array of ints.
struct IntArray_1414DB3A0
{
    int nCount;                         // 0x00
    int nSign;                          // 0x04
    int nCapacity;                      // 0x08
    char pad0C[0x04];                   // 0x0C
    int* pData;                         // 0x10
};

// Wipes and frees each array in a null-terminated argument list.
// 0x00000001414DB3A0
void sub_00000001414DB3A0(IntArray_1414DB3A0* pArray, ...)
{
    va_list args;
    __va_start(&args, pArray);
    for (IntArray_1414DB3A0* pCurrent = pArray; pCurrent; pCurrent = *(IntArray_1414DB3A0**)((args += 8) - 8))
    {
        if (pCurrent->pData)
        {
            for (int i = 0; i < pCurrent->nCount; ++i)
                pCurrent->pData[i] = 0;
            sub_000000014157AA04(pCurrent->pData);
            pCurrent->pData = 0;
            pCurrent->nCount = 0;
            pCurrent->nSign = 0;
            pCurrent->nCapacity = 0;
        }
    }
}
