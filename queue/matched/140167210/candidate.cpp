// 0x0000000140167210  empties a deque of callbacks, then releases what each of the 250 global pool slots holds

struct IFunctionImpl_140167210
{
    virtual void Destroy(bool bFree);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Function_140167210
{
    Tagged14005F1C0 tTag;
    void* aInlineData[4];

    IFunctionImpl_140167210* GetImpl()
    {
        if (tTag.bHeap)
            return reinterpret_cast<IFunctionImpl_140167210*>(tTag.nValue & ~1ull);
        return reinterpret_cast<IFunctionImpl_140167210*>(this);
    }

    void Reset()
    {
        IFunctionImpl_140167210* pImpl = GetImpl();
        if (pImpl)
        {
            pImpl->Destroy(false);
            sub_000000014005F1C0(&tTag);
        }
    }
};

struct Deque_140167210
{
    bool bActive;
    Function_140167210** ppMap;
    unsigned long long nMapSize;
    unsigned long long nOffset;
    unsigned long long nCount;
};

struct PoolSlot_0000000141E128C0
{
    virtual void Slot0();
    virtual void Release(void** ppMemory);
    void* aUnknown[2];
    void* pMemory;
};

extern PoolSlot_0000000141E128C0 g_0000000141E128C0[250];   // 0x0000000141E128C0
// iblis: differs typed as the 250 pool slots this loop walks and calls through, which byte storage cannot express

// 0x0000000140167210
void sub_0000000140167210(Deque_140167210* pDeque)
{
    pDeque->bActive = false;
    while (pDeque->nCount != 0)
    {
        pDeque->ppMap[(pDeque->nOffset >> 3) & (pDeque->nMapSize - 1)][pDeque->nOffset & 7].Reset();
        --pDeque->nCount;
        ++pDeque->nOffset;
    }

    for (int i = 0; i < 250; ++i)
    {
        PoolSlot_0000000141E128C0* pSlot = &g_0000000141E128C0[i];
        void* pMemory = pSlot->pMemory;
        pSlot->pMemory = nullptr;
        if (pMemory)
        {
            void* pReleased = pMemory;
            pSlot->Release(&pReleased);
        }
    }
}
