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
struct Array_14057F4B0;
Array_14057F4B0* sub_000000014057D3F0(Array_14057F4B0* pThis, const Array_14057F4B0* pOther);   // 0x000000014057D3F0
struct Array_14057F4B0;
void sub_000000014057F4B0(Array_14057F4B0* pThis, Array_14057F4B0* pOther);   // 0x000000014057F4B0

// A small vector: four elements inline; the capacity's top bit marks storage it does not own.
struct Vector_1405766C0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x50];             // 0x18

    __forceinline Vector_1405766C0(Vector_1405766C0&& other)
    {
        pData = aInline;
        nSize = 0;
        bNotOwned = 1; nCapacity = 4;
        sub_000000014057F4B0(reinterpret_cast<Array_14057F4B0*>(this), reinterpret_cast<Array_14057F4B0*>(&other));
    }
    __forceinline Vector_1405766C0& operator=(Vector_1405766C0&& other)
    {
        if (this != &other)
        {
            if (!bNotOwned)
            {
                void* p = pData;
                sub_0000000140BB4BD0()->Free(p);
                pData = 0;
            }
            sub_000000014057F4B0(reinterpret_cast<Array_14057F4B0*>(this), reinterpret_cast<Array_14057F4B0*>(&other));
        }
        return *this;
    }
    __forceinline ~Vector_1405766C0()
    {
        if (!bNotOwned)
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

// Swaps the components at two places; the moved-out one lives only as long as the swap.
// 0x00000001405766C0
void sub_00000001405766C0(Pool_1405766C0* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Item_1405766C0& tA = pPool->pElements[nIndexA];
    Item_1405766C0& tB = pPool->pElements[nIndexB];
    {
        Item_1405766C0 tTmp(static_cast<Item_1405766C0&&>(tA));
        ((Holder_14057D3F0*)sub_000000014057D3F0((Array_14057F4B0*)(reinterpret_cast<Holder_14057D3F0*>(&tA)), (const Array_14057F4B0*)(reinterpret_cast<const Holder_14057D3F0*>(&tB))));
        tB = static_cast<Item_1405766C0&&>(tTmp);
    }
}
