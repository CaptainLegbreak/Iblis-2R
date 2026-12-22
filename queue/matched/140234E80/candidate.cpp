struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_140235A90;
void sub_0000000140235A90(Array_140235A90* pArray);   // 0x0000000140235A90
struct Array_140235B10;
void sub_0000000140235B10(Array_140235B10* pArray);   // 0x0000000140235B10
struct Map_140069240;
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240

struct Buffer_140234E80
{
    void* pData;                  // 0x00
    long long nCount;             // 0x08
    long long nCapacity;          // 0x10 (negative when the storage is not owned)

    ~Buffer_140234E80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_140234E80
{
    char unk0x00[0x08];
    char a08[0x20];               // 0x08
    char a28[0x28];               // 0x28
    Buffer_140234E80 tFirst;      // 0x50
    char unk0x68[0x40];
    Buffer_140234E80 tSecond;     // 0xA8
    char unk0xC0[0x40];
    char a100[0x28];              // 0x100
    char a128[0x08];              // 0x128
};

// Destructor body: tears down the members in reverse order.
// 0x0000000140234E80
void sub_0000000140234E80(Object_140234E80* pThis)
{
    sub_0000000140235A90((Array_140235A90*)pThis->a128);
    sub_0000000140235B10((Array_140235B10*)pThis->a100);
    pThis->tSecond.~Buffer_140234E80();
    pThis->tFirst.~Buffer_140234E80();
    sub_0000000140069240((Map_140069240*)pThis->a28);
    sub_0000000140069240((Map_140069240*)pThis->a08);
}
