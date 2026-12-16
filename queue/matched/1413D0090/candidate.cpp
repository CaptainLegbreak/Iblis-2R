extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
// Clears a buffer list: empties every entry's text, drops the entry count, then empties the owner's own text.
struct Text_00000001413D0090
{
    char* pData;
    unsigned long long nLength;
};

struct Owner_00000001413D0090
{
    void* pUnk0x00;
    char* pData;                        // 0x08
    unsigned long long nLength;         // 0x10
    char aUnk0x18[0x18];
    unsigned nUnk0x30;                  // 0x30  the has-bits, cleared with memset as protobuf does
    Text_00000001413D0090** ppEntries;  // 0x38
    int nEntries;                       // 0x40
};

struct List_00000001413D0090
{
    Text_00000001413D0090** ppItems;
    int nCount;
};
inline void ClearEntries(Owner_00000001413D0090* p)
{
    List_00000001413D0090* pList = (List_00000001413D0090*)&p->ppEntries;
    for (int i = 0; i < pList->nCount; ++i)
    {
        Text_00000001413D0090* pEntry = pList->ppItems[i];
        pEntry->pData[0] = 0;
        pEntry->nLength = 0;
    }
    pList->nCount = 0;
}
inline void ClearText(Owner_00000001413D0090* p)
{
    memset(&p->nUnk0x30, 0, sizeof(p->nUnk0x30));
    p->pData[0] = 0;
    p->nLength = 0;
}

// 0x00000001413D0090
void sub_00000001413D0090(Owner_00000001413D0090* pOwner)
{
    ClearEntries(pOwner);
    ClearText(pOwner);
}
