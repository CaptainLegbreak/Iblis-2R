struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Buffer_14107A850
{
    void* pData;                       // 0x00
    unsigned long long nCount;         // 0x08
    long long nCapacity;               // 0x10, negative: storage not owned

    __forceinline ~Buffer_14107A850()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Object_140751D80;
void sub_0000000140751D80(Object_140751D80* pMember);   // 0x0000000140751D80
struct Object_140751D80
{
    char aData[0x80];

    __forceinline ~Object_140751D80() { sub_0000000140751D80(this); }
};
struct Value_14107A850
{
    Object_140751D80 tMember;          // 0x00
    Buffer_14107A850 tBuffer;          // 0x80
};
struct Record_14107A850
{
    Buffer_14107A850 tFirst;           // 0x00
    char aPad18[0x10];
    Value_14107A850 tValue;            // 0x28

    ~Record_14107A850();
};
// Destroys the record's members in reverse order: the value with its buffer, then the first buffer.
// 0x000000014107A850
Record_14107A850::~Record_14107A850()
{
}
