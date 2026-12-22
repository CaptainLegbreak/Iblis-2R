// Swaps two components of an EnTT storage: a small vector and a number.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Holder_14057D3F0;
Holder_14057D3F0* sub_000000014057D3F0(Holder_14057D3F0* pThis, const Holder_14057D3F0* pOther);   // 0x000000014057D3F0
void sub_000000014057F4B0(Holder_14057D3F0* pThis, const Holder_14057D3F0* pOther);   // 0x000000014057F4B0

// A small vector: four elements inline; the capacity's top bit marks storage it does not own.
struct Vector_1405766C0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char aInline[0x50];             // 0x18

    __forceinline Vector_1405766C0(Vector_1405766C0&& other)
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x8000000000000004;
        sub_000000014057F4B0(reinterpret_cast<Holder_14057D3F0*>(this), reinterpret_cast<const Holder_14057D3F0*>(&other));
    }
    __forceinline Vector_1405766C0& operator=(Vector_1405766C0&& other)
    {
        if (this != &other)
        {
            if (nCapacity >= 0)
            {
                void* p = pData;
                sub_0000000140BB4BD0()->Free(p);
                pData = 0;
            }
            sub_000000014057F4B0(reinterpret_cast<Holder_14057D3F0*>(this), reinterpret_cast<const Holder_14057D3F0*>(&other));
        }
        return *this;
    }
    __forceinline ~Vector_1405766C0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Item_1405766C0
{
    Vector_1405766C0 tElements;     // 0x00
    int nValue;                     // 0x68
};

struct Pool_1405766C0
{
    char unk0x00[0x38];
    Item_1405766C0* pElements;                // 0x38
};

// 0x00000001405766C0
void sub_00000001405766C0(Pool_1405766C0* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Item_1405766C0& tA = pPool->pElements[nIndexA];
    Item_1405766C0& tB = pPool->pElements[nIndexB];
    Item_1405766C0 tTmp(static_cast<Item_1405766C0&&>(tA));
    sub_000000014057D3F0(reinterpret_cast<Holder_14057D3F0*>(&tA), reinterpret_cast<const Holder_14057D3F0*>(&tB));
    tB = static_cast<Item_1405766C0&&>(tTmp);
}
