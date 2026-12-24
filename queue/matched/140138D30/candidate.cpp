// 0x0000000140138D30  empties a deque of callbacks, then releases what each of the 250 global pool slots holds

struct IFunctionImpl_140138D30
{
    virtual void Destroy(bool bFree);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Function_140138D30
{
    Tagged14005F1C0 tTag;
    void* aInlineData[4];

    IFunctionImpl_140138D30* GetImpl()
    {
        if (tTag.bHeap)
            return reinterpret_cast<IFunctionImpl_140138D30*>(tTag.nValue & ~1ull);
        return reinterpret_cast<IFunctionImpl_140138D30*>(this);
    }

    void Reset()
    {
        IFunctionImpl_140138D30* pImpl = GetImpl();
        if (pImpl)
        {
            pImpl->Destroy(false);
            sub_000000014005EF70(&tTag);
        }
    }
};

struct Deque_140138D30
{
    bool bActive;
    Function_140138D30** ppMap;
    unsigned long long nMapSize;
    unsigned long long nOffset;
    unsigned long long nCount;
};

struct PoolSlot_0000000141D23640
{
    virtual void Slot0();
    virtual void Release(void** ppMemory);
    void* aUnknown[2];
    void* pMemory;
};

extern PoolSlot_0000000141D23640 g_0000000141D23640[250];   // 0x0000000141D23640

// 0x0000000140138D30
void sub_0000000140138D30(Deque_140138D30* pDeque)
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
        PoolSlot_0000000141D23640* pSlot = &g_0000000141D23640[i];
        void* pMemory = pSlot->pMemory;
        pSlot->pMemory = nullptr;
        if (pMemory)
        {
            void* pReleased = pMemory;
            pSlot->Release(&pReleased);
        }
    }
}
