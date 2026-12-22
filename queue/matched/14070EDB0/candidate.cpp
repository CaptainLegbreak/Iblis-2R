struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct SharedPtr_140548190;
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190

struct Element_14057F740
{
    char _unk0x00[0x10];
};

struct Member38_14057E040
{
    Element_14057F740* pData;
    unsigned long long nCount;
    long long nCapacity;
};

struct Record_140710BD0
{
    Member38_14057E040 tArray;
    Element_14057F740 aStorage[16];
};

void sub_000000014057ED20(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057ED20
Member38_14057E040* sub_000000014057F740(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057F740

// Destroys the elements and frees owned storage.
inline void Release_14070EDB0(Member38_14057E040* pArray)
{
    sub_0000000140548190((SharedPtr_140548190*)pArray->pData, (SharedPtr_140548190*)(pArray->pData + pArray->nCount));
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Owner_14070EDB0
{
    char aUnk00[0x38];
    Record_140710BD0* pFirst;               // 0x38
};

// Swaps two entries of the vector of 0x118-byte small arrays through a temporary.
// 0x000000014070EDB0
void sub_000000014070EDB0(Owner_14070EDB0* pThis, unsigned long long nFirst, unsigned long long nSecond)
{
    Record_140710BD0* pA = &pThis->pFirst[nFirst];
    Record_140710BD0* pB = &pThis->pFirst[nSecond];
    Record_140710BD0 tTemp;
    tTemp.tArray.pData = tTemp.aStorage;
    tTemp.tArray.nCount = 0;
    tTemp.tArray.nCapacity = 0x8000000000000010ull;
    sub_000000014057ED20(&tTemp.tArray, &pA->tArray);
    sub_000000014057F740(&pA->tArray, &pB->tArray);
    if (pB != &tTemp)
    {
        Member38_14057E040* pArray = &pB->tArray;
        sub_0000000140548190((SharedPtr_140548190*)pArray->pData, (SharedPtr_140548190*)(pArray->pData + pArray->nCount));
        if (pArray->nCapacity >= 0)
        {
            void* pMemory = pArray->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pArray->pData = nullptr;
        }
        sub_000000014057ED20(pArray, &tTemp.tArray);
    }
    Release_14070EDB0(&tTemp.tArray);
}
