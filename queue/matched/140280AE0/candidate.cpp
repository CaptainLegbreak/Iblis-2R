// 0x0000000140280AE0  adds the entry to the list and bubble-sorts the list by position

struct Entry_140280AE0
{
    char unk0x00[0x60];
    int nX;                                 // 0x60
    int nY;                                 // 0x64
    int nWidth;                             // 0x68
    int nHeight;                            // 0x6C
};

struct Array_1402811F0
{
    Entry_140280AE0** ppData;               // 0x00
    unsigned long long nCount;              // 0x08
};

struct Owner_140280AE0
{
    char unk0x00[0x10];
    Array_1402811F0 tList;                   // 0x10
};

void sub_00000001402811F0(Array_1402811F0* pArray, void* const& pValue);   // 0x00000001402811F0

// 0x0000000140280AE0
void sub_0000000140280AE0(Owner_140280AE0* pThis, Entry_140280AE0* pEntry)
{
    sub_00000001402811F0(&pThis->tList, *(void*const*)(&pEntry));
    unsigned long long nCount = pThis->tList.nCount;
    Entry_140280AE0** ppData = pThis->tList.ppData;
    if (nCount > 1)
    {
        unsigned long long nLast = nCount - 1;
        for (unsigned long long nPass = nLast; nPass; --nPass)
        {
            unsigned long long i = 0;
            do
            {
                Entry_140280AE0* pNext = ppData[i + 1];
                Entry_140280AE0* pCurrent = ppData[i];
                if (pCurrent->nX >= pNext->nX + pNext->nWidth || pCurrent->nY >= pNext->nY + pNext->nHeight)
                {
                    ppData[i] = pNext;
                    ppData[i + 1] = pCurrent;
                }
            } while (++i < nLast);
        }
    }
}
