struct Entry_140128130
{
    int nType;                      // 0x00
    int pad_0004;                   // 0x04
    int nId;                        // 0x08
};

void* sub_000000014006EC60(void* pObject);   // 0x000000014006EC60
// iblis: differs the object arrives in rcx and is passed straight through (as 0x140128690 also does); other units declare no parameter
int sub_0000000140116700(int nId);   // 0x0000000140116700

// 0x0000000140128130
int sub_0000000140128130(void* pObject, Entry_140128130* pEntry)
{
    if (pEntry)
    {
        Entry_140128130* pFound = (Entry_140128130*)sub_000000014006EC60(pObject);
        if (pFound)
        {
            if (pFound->nType != 0 || pEntry->nType != 1 || sub_0000000140116700(pEntry->nId) != pFound->nId)
            {
                return 0;
            }
        }
    }
    return 1;
}
