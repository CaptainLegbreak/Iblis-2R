// Frees both vectors' storage (the byte vector first, then the int vector), leaving them empty.
struct sub_0000000141440F80_Object
{
    unsigned char aUnk00[0x10];
    unsigned int* pIntFirst;                // 0x10
    unsigned int* pIntLast;                 // 0x18
    unsigned int* pIntEnd;                  // 0x20
    unsigned char* pByteFirst;              // 0x28
    unsigned char* pByteLast;               // 0x30
    unsigned char* pByteEnd;                // 0x38
};

void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

// 0x0000000141440F80
void sub_0000000141440F80(sub_0000000141440F80_Object* pThis)
{
    if (pThis->pByteFirst)
    {
        sub_00000001407C3A90(pThis->pByteFirst, pThis->pByteEnd - pThis->pByteFirst);
        pThis->pByteFirst = nullptr;
        pThis->pByteLast = nullptr;
        pThis->pByteEnd = nullptr;
    }
    if (pThis->pIntFirst)
    {
        sub_00000001407C3A90(pThis->pIntFirst, (pThis->pIntEnd - pThis->pIntFirst) * sizeof(unsigned int));
        pThis->pIntFirst = nullptr;
        pThis->pIntLast = nullptr;
        pThis->pIntEnd = nullptr;
    }
}
