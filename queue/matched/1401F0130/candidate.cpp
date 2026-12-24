struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_1401F0D40;
void sub_00000001401F0D40(Array_1401F0D40* pArray);   // 0x00000001401F0D40
struct Array_1401F0DC0;
void sub_00000001401F0DC0(Array_1401F0DC0* pArray);   // 0x00000001401F0DC0
struct Map_140063F50;
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50

struct Buffer_1401F0130
{
    void* pData;                  // 0x00
    long long nCount;             // 0x08
    long long nCapacity;          // 0x10 (negative when the storage is not owned)

    ~Buffer_1401F0130()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_1401F0130
{
    char unk0x00[0x08];
    char a08[0x20];               // 0x08
    char a28[0x28];               // 0x28
    Buffer_1401F0130 tFirst;      // 0x50
    char unk0x68[0x40];
    Buffer_1401F0130 tSecond;     // 0xA8
    char unk0xC0[0x40];
    char a100[0x28];              // 0x100
    char a128[0x08];              // 0x128
};

// Destructor body: tears down the members in reverse order.
// 0x00000001401F0130
void sub_00000001401F0130(Object_1401F0130* pThis)
{
    sub_00000001401F0D40((Array_1401F0D40*)pThis->a128);
    sub_00000001401F0DC0((Array_1401F0DC0*)pThis->a100);
    pThis->tSecond.~Buffer_1401F0130();
    pThis->tFirst.~Buffer_1401F0130();
    sub_0000000140063F50((Map_140063F50*)pThis->a28);
    sub_0000000140063F50((Map_140063F50*)pThis->a08);
}
