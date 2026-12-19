extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct SharedBuffer_140953FE0
{
    long volatile nRefs;   // 0x00
};

struct Bytes16_140953A70
{
    char a[16];
};

struct Entry_140953FE0
{
    SharedBuffer_140953FE0* pBuffer;   // 0x00
    int n08;                           // 0x08
    Bytes16_140953A70 t0C;             // 0x0C
    char pad1C[0x4];
};

struct D2Interface14092C060Strc
{
    virtual void Virtual00();
    virtual int Virtual01(void* pArg, int nValue);
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Free(void* pMemory);
};

struct Array_140953A70
{
    Entry_140953FE0* pData;     // 0x00
    long long nSize;            // 0x08
    long long nCapacity;        // 0x10
};

extern SharedBuffer_140953FE0 g_0000000141D2C200;   // 0x0000000141D2C200
extern D2Interface14092C060Strc* g_0000000141F25B80;   // 0x0000000141F25B80
void sub_0000000140953FE0(Entry_140953FE0* pBegin, Entry_140953FE0* pEnd);   // 0x0000000140953FE0

// Moves the entries into pDest (each source keeps the shared empty buffer), destroys the
// old range and frees the storage when the array owns it.
// 0x0000000140953A70
void sub_0000000140953A70(Array_140953A70* pArray, Entry_140953FE0* pDest)
{
    Entry_140953FE0* pEnd = pArray->pData + pArray->nSize;
    Entry_140953FE0* pOut = pDest;
    for (Entry_140953FE0* p = pArray->pData; p != pEnd; ++p)
    {
        pOut->pBuffer = p->pBuffer;
        _InterlockedIncrement(&g_0000000141D2C200.nRefs);
        p->pBuffer = &g_0000000141D2C200;
        pOut->n08 = p->n08;
        pOut->t0C = p->t0C;
        ++pOut;
    }
    sub_0000000140953FE0(pArray->pData, pArray->pData + pArray->nSize);
    if (pArray->nCapacity >= 0)
    {
        g_0000000141F25B80->Free(pArray->pData);
        pArray->pData = 0;
    }
}
