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
    int nUnk0x30;                       // 0x30
    Text_00000001413D0090** ppEntries;  // 0x38
    int nEntries;                       // 0x40
};

inline void ClearEntries(Owner_00000001413D0090* p)
{
    for (int i = 0; i < p->nEntries; ++i)
    {
        p->ppEntries[i]->pData[0] = 0;
        p->ppEntries[i]->nLength = 0;
    }
    p->nEntries = 0;
}
inline void ClearText(Owner_00000001413D0090* p)
{
    p->nUnk0x30 = 0;
    p->pData[0] = 0;
    p->nLength = 0;
}

// 0x00000001413D0090
void sub_00000001413D0090(Owner_00000001413D0090* pOwner)
{
    ClearEntries(pOwner);
    ClearText(pOwner);
}
