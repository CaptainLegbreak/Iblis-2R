void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90
struct String1407C45F0
{
    union
    {
        char szBuffer[16];
        char* pData;
    };
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// Move assignment: frees our heap text, takes the other string's storage and leaves it empty.
// 0x00000001407C45F0
String1407C45F0* sub_00000001407C45F0(String1407C45F0* pThis, String1407C45F0* pOther)
{
    if (pThis != pOther)
    {
        unsigned long long nCapacity = pThis->nCapacity;
        if (nCapacity >= 16)
        {
            sub_00000001407C3A90(pThis->pData, nCapacity + 1);
        }
        pThis->nCapacity = 15;
        pThis->nSize = 0;
        pThis->szBuffer[0] = 0;
        *pThis = *pOther;
        pOther->nSize = 0;
        pOther->nCapacity = 15;
        pOther->szBuffer[0] = 0;
    }
    return pThis;
}
