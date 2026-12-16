class Resource_140A425B0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

class Heap_140A425B0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140A425B0
{
    char _unk0x00[0x8];
    Resource_140A425B0* pMain;              // 0x08
    char _unk0x10[0x8];
    void* pData;                            // 0x18
    Resource_140A425B0* aViews[5];          // 0x20
};

struct Owner_140A425B0
{
    char _unk0x00[0x10];
    Heap_140A425B0* pHeap;                  // 0x10
};

// 0x0000000140A425B0
void sub_0000000140A425B0(Owner_140A425B0* pOwner, Entry_140A425B0* pEntry)
{
    if (!pEntry)
        return;
    long long nViews = 5;
    if (pEntry->pMain)
        pEntry->pMain->Release();
    pEntry->pMain = nullptr;
    Resource_140A425B0** ppView = pEntry->aViews;
    do
    {
        if (*ppView)
            (*ppView)->Release();
        *ppView = nullptr;
        ++ppView;
    } while (--nViews);
    pOwner->pHeap->Free(pEntry->pData);
    pOwner->pHeap->Free(pEntry);
}
