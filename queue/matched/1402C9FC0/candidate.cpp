// 0x00000001402C9FC0  adds the entry to the list and bubble-sorts the list by position

struct Entry_1402C9FC0
{
    char unk0x00[0x60];
    int nX;                                 // 0x60
    int nY;                                 // 0x64
    int nWidth;                             // 0x68
    int nHeight;                            // 0x6C
};

struct Array_1402CA6E0
{
    Entry_1402C9FC0** ppData;               // 0x00
    unsigned long long nCount;              // 0x08
};

struct Owner_1402C9FC0
{
    char unk0x00[0x10];
    Array_1402CA6E0 tList;                   // 0x10
};

void sub_00000001402CA6E0(Array_1402CA6E0* pArray, void* const& pValue);   // 0x00000001402CA6E0

// 0x00000001402C9FC0
void sub_00000001402C9FC0(Owner_1402C9FC0* pThis, Entry_1402C9FC0* pEntry)
{
    sub_00000001402CA6E0(&pThis->tList, *(void*const*)(&pEntry));
    unsigned long long nCount = pThis->tList.nCount;
    Entry_1402C9FC0** ppData = pThis->tList.ppData;
    if (nCount > 1)
    {
        unsigned long long nLast = nCount - 1;
        for (unsigned long long nPass = nLast; nPass; --nPass)
        {
            unsigned long long i = 0;
            do
            {
                Entry_1402C9FC0* pNext = ppData[i + 1];
                Entry_1402C9FC0* pCurrent = ppData[i];
                if (pCurrent->nX >= pNext->nX + pNext->nWidth || pCurrent->nY >= pNext->nY + pNext->nHeight)
                {
                    ppData[i] = pNext;
                    ppData[i + 1] = pCurrent;
                }
            } while (++i < nLast);
        }
    }
}
