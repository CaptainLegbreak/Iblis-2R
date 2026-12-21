struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Field_00000001408620E0
{
    char unk0x00[0x20];
};

struct List_00000001408620E0
{
    char unk0x00[0x20];
};

void sub_0000000140145450(Field_00000001408620E0* pField);   // 0x0000000140145450
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_000000014088B020(List_00000001408620E0* pList);     // 0x000000014088B020

struct String_00000001408620E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)

    ~String_00000001408620E0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Record_00000001408620E0
{
    char unk0x00[0x8];
    String_00000001408620E0 name;           // 0x08
    char unk0x20[0x10];
    List_00000001408620E0 list;             // 0x30
    Field_00000001408620E0 fields[6];       // 0x50

    void Destroy();
};

// Destroys the six fields (last first), the list and the name.
// 0x00000001408620E0
void Record_00000001408620E0::Destroy()
{
    sub_0000000140145450(&fields[5]);
    sub_0000000140145450(&fields[4]);
    sub_0000000140145450(&fields[3]);
    sub_0000000140145450(&fields[2]);
    sub_0000000140145450(&fields[1]);
    sub_0000000140145450(&fields[0]);
    sub_000000014088B020(&list);
    name.~String_00000001408620E0();
}
