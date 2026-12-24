struct Entry_1401071F0
{
    int nType;                      // 0x00
    int pad_0004;                   // 0x04
    int nId;                        // 0x08
};

void* sub_0000000140067500(void* pObject);   // 0x0000000140067500
// iblis: differs the object arrives in rcx and is passed straight through (as 0x140107760 also does); other units declare no parameter
int sub_00000001400F5790(int nId);   // 0x00000001400F5790

// 0x00000001401071F0
int sub_00000001401071F0(void* pObject, Entry_1401071F0* pEntry)
{
    if (pEntry)
    {
        Entry_1401071F0* pFound = (Entry_1401071F0*)sub_0000000140067500(pObject);
        if (pFound)
        {
            if (pFound->nType != 0 || pEntry->nType != 1 || sub_00000001400F5790(pEntry->nId) != pFound->nId)
            {
                return 0;
            }
        }
    }
    return 1;
}
