struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140088E90
{
    void MoveFrom(String_140088E90& other);   // 0x0000000140088E90
};

struct Buffer_1405BAC00;
void sub_00000001405BC490(Buffer_1405BAC00* pTo, const Buffer_1405BAC00* pFrom);   // 0x00000001405BC490

struct Buffer_1405BAC00
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned

    __forceinline Buffer_1405BAC00& operator=(const Buffer_1405BAC00& other)
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
        sub_00000001405BC490(this, &other);
        return *this;
    }
};

struct Payload_1405BAC00
{
    char aData[0xB8];

    __forceinline Payload_1405BAC00& operator=(const Payload_1405BAC00& other)
    {
        ((String_140088E90*)this)->MoveFrom((String_140088E90&)other);
        return *this;
    }
};

struct Last_1405BAC00
{
    Buffer_1405BAC00 tBuffer;               // 0x00
    unsigned char bFlag;                    // 0x18
};

struct Nested_1405BAC00
{
    Payload_1405BAC00 tPayload;             // 0x00
    int nValue;                             // 0xB8
    Last_1405BAC00 tLast;                   // 0xC0
};

struct Object_1405BAC00
{
    int nKind;                              // 0x00
    alignas(8) Nested_1405BAC00 tNested;    // 0x08

    Object_1405BAC00& operator=(const Object_1405BAC00& other);
};

// Copy-assigns the object member by member.
// 0x00000001405BAC00
Object_1405BAC00& Object_1405BAC00::operator=(const Object_1405BAC00& other)
{
    nKind = other.nKind;
    tNested = other.tNested;
    return *this;
}

