// Resets the object's state fields, then destroys every 16-byte entry of its array and empties it.
struct Entry_141181780
{
    void* p0;
    void* p8;
};
struct Array_141181780
{
    Entry_141181780* pData;
    unsigned long long nCount;
};
struct Object_141181780
{
    void* unk0x00;
    Array_141181780* pArray;   // 0x08
    int nState;   // 0x10
    int unk0x14;
    void* pCurrent;   // 0x18
    unsigned short nFlags;   // 0x20
    unsigned char nMode;   // 0x22
};
void sub_0000000140A7D770(Entry_141181780* pEntry);   // 0x0000000140A7D770

// 0x0000000141181780
void sub_0000000141181780(Object_141181780* pThis)
{
    pThis->pCurrent = nullptr;
    pThis->nFlags = 0;
    pThis->nMode = 0;
    pThis->nState = 0;
    Array_141181780* pArray = pThis->pArray;
    if (pArray)
    {
        for (int i = 0; i < pArray->nCount; ++i)
        {
            sub_0000000140A7D770(&pArray->pData[i]);
            pArray = pThis->pArray;
        }
        pArray->nCount = 0;
    }
}
