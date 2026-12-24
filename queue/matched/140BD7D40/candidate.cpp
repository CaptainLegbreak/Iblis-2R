
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_140BD7D40
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Buffer_140BD7D40()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Block_140BD7D40
{
    Buffer_140BD7D40 tBuffer;               // 0x00
    void* aData[8];                         // 0x18

    Block_140BD7D40(Block_140BD7D40&& other);   // 0x0000000140488540
};

struct Result_140BD7D40
{
    void* aData[2];

    ~Result_140BD7D40();
};

struct Optional_140BD7D40
{
    alignas(8) unsigned char aStorage[sizeof(Block_140BD7D40)];   // 0x00
    bool bHasValue;                         // 0x58

    Optional_140BD7D40(Optional_140BD7D40&& other) : bHasValue(other.bHasValue)
    {
        if (bHasValue)
            new (aStorage) Block_140BD7D40(static_cast<Block_140BD7D40&&>(other.Get()));
    }

    Block_140BD7D40& Get()
    {
        return *reinterpret_cast<Block_140BD7D40*>(aStorage);
    }

    ~Optional_140BD7D40()
    {
        if (bHasValue)
            Get().~Block_140BD7D40();
    }

    Result_140BD7D40 sub_0000000140BA58F0();   // 0x0000000140BA58F0
};

// 0x0000000140BD7D40
Result_140BD7D40 sub_0000000140BD7D40(Optional_140BD7D40&& tSource)
{
    Optional_140BD7D40 tCopy(static_cast<Optional_140BD7D40&&>(tSource));
    return tCopy.sub_0000000140BA58F0();
}
