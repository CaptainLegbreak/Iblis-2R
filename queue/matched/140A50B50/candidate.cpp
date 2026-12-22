struct Element_140A565B0
{
    char pad0x00[0x28];
};

struct Array_0000000140A50B50
{
    Element_140A565B0* pData;           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline void Clear();
};

struct List_0000000140A50B50;
void sub_0000000140A5C290(Array_0000000140A50B50* pArray, List_0000000140A50B50* pSource);   // 0x0000000140A5C290
void sub_0000000140A565B0(Element_140A565B0* pFirst, Element_140A565B0* pLast);   // 0x0000000140A565B0
struct List_0000000140A50B50
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Target_0000000140A50B50
{
    virtual void Unknown00() = 0;
};

struct Device_0000000140A50B50
{
    char pad0x00[0x80];
    struct Sink_0000000140A50B50* pSink;    // 0x80
};

struct Sink_0000000140A50B50
{
    virtual void Slot00() = 0; virtual void Slot08() = 0; virtual void Slot10() = 0; virtual void Slot18() = 0;
    virtual void Slot20() = 0; virtual void Slot28() = 0; virtual void Slot30() = 0; virtual void Slot38() = 0;
    virtual void Slot40() = 0; virtual void Slot48() = 0; virtual void Slot50() = 0; virtual void Slot58() = 0;
    virtual void Slot60() = 0; virtual void Slot68() = 0; virtual void Slot70() = 0; virtual void Slot78() = 0;
    virtual void Slot80() = 0; virtual void Slot88() = 0; virtual void Slot90() = 0; virtual void Slot98() = 0;
    virtual void SlotA0() = 0; virtual void SlotA8() = 0; virtual void SlotB0() = 0; virtual void SlotB8() = 0;
    virtual void SlotC0() = 0; virtual void SlotC8() = 0; virtual void SlotD0() = 0; virtual void SlotD8() = 0;
    virtual void Submit(void* pBuffer) = 0;   // 0xE0
};

struct Batch_0000000140A50B50
{
    char pad0x00[0x08];
    void* pBuffer;                          // 0x08
    char pad0x10[0x08];
    List_0000000140A50B50 items;            // 0x18
    List_0000000140A50B50 ranges;           // 0x30
};

void sub_0000000140A5C290(Array_0000000140A50B50* pArray, List_0000000140A50B50* pSource);   // 0x0000000140A5C290
void sub_0000000140A5BFA0(List_0000000140A50B50* pList, List_0000000140A50B50* pSource);   // 0x0000000140A5BFA0
void sub_0000000140A565B0(Element_140A565B0* pFirst, Element_140A565B0* pLast);   // 0x0000000140A565B0

__forceinline void Array_0000000140A50B50::Clear() { sub_0000000140A565B0(pData, pData + nCount); nCount = 0; }

struct Context_0000000140A50B50
{
    char pad0x00[0x40];
    Device_0000000140A50B50* pDevice;       // 0x40
    char pad0x48[0xA0 - 0x48];
    Array_0000000140A50B50 items;           // 0xA0
    List_0000000140A50B50 ranges;           // 0xB8

    void Flush(Batch_0000000140A50B50* pBatch);
};

// Submits the batch buffer, takes its items and ranges, then destroys and clears the copies.
// 0x0000000140A50B50
void Context_0000000140A50B50::Flush(Batch_0000000140A50B50* pBatch)
{
    pDevice->pSink->Submit(pBatch->pBuffer);
    sub_0000000140A5C290(&items, &pBatch->items);
    sub_0000000140A5BFA0(&ranges, &pBatch->ranges);
    items.Clear();
    ranges.nCount = 0;
}

