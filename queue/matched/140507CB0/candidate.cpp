// Swaps two components of an EnTT storage: a small vector and a number.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Holder_14050E9E0;
struct Array_140510AA0;
Array_140510AA0* sub_000000014050E9E0(Array_140510AA0* pThis, const Array_140510AA0* pOther);   // 0x000000014050E9E0
struct Array_140510AA0;
void sub_0000000140510AA0(Array_140510AA0* pThis, Array_140510AA0* pOther);   // 0x0000000140510AA0

// A small vector: four elements inline; the capacity's top bit marks storage it does not own.
struct Vector_140507CB0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x50];             // 0x18

    __forceinline Vector_140507CB0(Vector_140507CB0&& other)
    {
        pData = aInline;
        nSize = 0;
        bNotOwned = 1; nCapacity = 4;
        sub_0000000140510AA0(reinterpret_cast<Array_140510AA0*>(this), reinterpret_cast<Array_140510AA0*>(&other));
    }
    __forceinline Vector_140507CB0& operator=(Vector_140507CB0&& other)
    {
        if (this != &other)
        {
            if (!bNotOwned)
            {
                void* p = pData;
                sub_0000000140B3AC60()->Free(p);
                pData = 0;
            }
            sub_0000000140510AA0(reinterpret_cast<Array_140510AA0*>(this), reinterpret_cast<Array_140510AA0*>(&other));
        }
        return *this;
    }
    __forceinline ~Vector_140507CB0()
    {
        if (!bNotOwned)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Item_140507CB0
{
    Vector_140507CB0 tElements;     // 0x00
    int nValue;                     // 0x68
};

struct Pool_140507CB0
{
    char unk0x00[0x38];
    Item_140507CB0* pElements;                // 0x38
};

// Swaps the components at two places; the moved-out one lives only as long as the swap.
// 0x0000000140507CB0
void sub_0000000140507CB0(Pool_140507CB0* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Item_140507CB0& tA = pPool->pElements[nIndexA];
    Item_140507CB0& tB = pPool->pElements[nIndexB];
    {
        Item_140507CB0 tTmp(static_cast<Item_140507CB0&&>(tA));
        ((Holder_14050E9E0*)sub_000000014050E9E0((Array_140510AA0*)(reinterpret_cast<Holder_14050E9E0*>(&tA)), (const Array_140510AA0*)(reinterpret_cast<const Holder_14050E9E0*>(&tB))));
        tB = static_cast<Item_140507CB0&&>(tTmp);
    }
}
