struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Buffer_1410FEE00
{
    void* pData;                       // 0x00
    unsigned long long nCount;         // 0x08
    long long nCapacity;               // 0x10, negative: storage not owned

    __forceinline ~Buffer_1410FEE00()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Object_1407C28C0;
void sub_00000001407C28C0(Object_1407C28C0* pMember);   // 0x00000001407C28C0
struct Object_1407C28C0
{
    char aData[0x80];

    __forceinline ~Object_1407C28C0() { sub_00000001407C28C0(this); }
};
struct Value_1410FEE00
{
    Object_1407C28C0 tMember;          // 0x00
    Buffer_1410FEE00 tBuffer;          // 0x80
};
struct Record_1410FEE00
{
    Buffer_1410FEE00 tFirst;           // 0x00
    char aPad18[0x10];
    Value_1410FEE00 tValue;            // 0x28

    ~Record_1410FEE00();
};
// Destroys the record's members in reverse order: the value with its buffer, then the first buffer.
// 0x00000001410FEE00
Record_1410FEE00::~Record_1410FEE00()
{
}
