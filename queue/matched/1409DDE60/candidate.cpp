struct Element_1409E38C0
{
    char pad0x00[0x28];
};

struct Array_00000001409DDE60
{
    Element_1409E38C0* pData;           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline void Clear();
};

struct List_00000001409DDE60;
void sub_00000001409E95A0(Array_00000001409DDE60* pArray, List_00000001409DDE60* pSource);   // 0x00000001409E95A0
void sub_00000001409E38C0(Element_1409E38C0* pFirst, Element_1409E38C0* pLast);   // 0x00000001409E38C0
struct List_00000001409DDE60
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Target_00000001409DDE60
{
    virtual void Unknown00() = 0;
};

struct Device_00000001409DDE60
{
    char pad0x00[0x80];
    struct Sink_00000001409DDE60* pSink;    // 0x80
};

struct Sink_00000001409DDE60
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

struct Batch_00000001409DDE60
{
    char pad0x00[0x08];
    void* pBuffer;                          // 0x08
    char pad0x10[0x08];
    List_00000001409DDE60 items;            // 0x18
    List_00000001409DDE60 ranges;           // 0x30
};

void sub_00000001409E95A0(Array_00000001409DDE60* pArray, List_00000001409DDE60* pSource);   // 0x00000001409E95A0
void sub_00000001409E92B0(List_00000001409DDE60* pList, List_00000001409DDE60* pSource);   // 0x00000001409E92B0
void sub_00000001409E38C0(Element_1409E38C0* pFirst, Element_1409E38C0* pLast);   // 0x00000001409E38C0

__forceinline void Array_00000001409DDE60::Clear() { sub_00000001409E38C0(pData, pData + nCount); nCount = 0; }

struct Context_00000001409DDE60
{
    char pad0x00[0x40];
    Device_00000001409DDE60* pDevice;       // 0x40
    char pad0x48[0xA0 - 0x48];
    Array_00000001409DDE60 items;           // 0xA0
    List_00000001409DDE60 ranges;           // 0xB8

    void Flush(Batch_00000001409DDE60* pBatch);
};

// Submits the batch buffer, takes its items and ranges, then destroys and clears the copies.
// 0x00000001409DDE60
void Context_00000001409DDE60::Flush(Batch_00000001409DDE60* pBatch)
{
    pDevice->pSink->Submit(pBatch->pBuffer);
    sub_00000001409E95A0(&items, &pBatch->items);
    sub_00000001409E92B0(&ranges, &pBatch->ranges);
    items.Clear();
    ranges.nCount = 0;
}

