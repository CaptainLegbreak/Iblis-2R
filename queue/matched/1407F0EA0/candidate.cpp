struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Field_00000001407F0EA0
{
    char unk0x00[0x20];
};

struct Map_140819C20
{
    char unk0x00[0x20];
};

void sub_000000014011F900(Field_00000001407F0EA0* pField);   // 0x000000014011F900
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140819C20(Map_140819C20* pMap);   // 0x0000000140819C20

struct String_00000001407F0EA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)

    ~String_00000001407F0EA0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Record_00000001407F0EA0
{
    char unk0x00[0x8];
    String_00000001407F0EA0 name;           // 0x08
    char unk0x20[0x10];
    Map_140819C20 list;             // 0x30
    Field_00000001407F0EA0 fields[6];       // 0x50

    void Destroy();
};

// Destroys the six fields (last first), the list and the name.
// 0x00000001407F0EA0
void Record_00000001407F0EA0::Destroy()
{
    sub_000000014011F900(&fields[5]);
    sub_000000014011F900(&fields[4]);
    sub_000000014011F900(&fields[3]);
    sub_000000014011F900(&fields[2]);
    sub_000000014011F900(&fields[1]);
    sub_000000014011F900(&fields[0]);
    sub_0000000140819C20(&list);
    name.~String_00000001407F0EA0();
}
