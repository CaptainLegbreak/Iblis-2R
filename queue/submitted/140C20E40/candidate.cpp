// Source by chat 2r-cl07 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.

#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Block_140C20E40;

// A string with a 0x3C-character inline buffer; the capacity's top bit marks a buffer it does not own.
struct String_140085BF0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x3D];                         // 0x18

    ~String_140085BF0()
    {
        if (!bNotOwned)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
String_140085BF0* sub_0000000140085BF0(String_140085BF0* pString, const char* szText);   // 0x0000000140085BF0

struct Buffer_140C20E40
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Buffer_140C20E40()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Block_140C20E40
{
    Buffer_140C20E40 tBuffer;               // 0x00
    void* aData[8];                         // 0x18

    Block_140C20E40(Block_140C20E40&& other);   // 0x00000001404D4C60
    Block_140C20E40(String_140085BF0&& other) : Block_140C20E40(reinterpret_cast<Block_140C20E40&&>(other)) {}
};

struct Result_140C20E40
{
    void* aData[2];

    ~Result_140C20E40();
};

struct Optional_140C20E40
{
    explicit Optional_140C20E40(String_140085BF0&& tValue) : bHasValue(true)
    {
        new (aStorage) Block_140C20E40(static_cast<String_140085BF0&&>(tValue));
    }

    alignas(8) unsigned char aStorage[sizeof(Block_140C20E40)];   // 0x00
    bool bHasValue;                         // 0x58

    Optional_140C20E40(Optional_140C20E40&& other) : bHasValue(other.bHasValue)
    {
        if (bHasValue)
            new (aStorage) Block_140C20E40(static_cast<Block_140C20E40&&>(other.Get()));
    }

    Block_140C20E40& Get()
    {
        return *reinterpret_cast<Block_140C20E40*>(aStorage);
    }

    ~Optional_140C20E40()
    {
        if (bHasValue)
            Get().~Block_140C20E40();
        bHasValue = false;
    }

    Result_140C20E40 sub_0000000140C205C0();   // 0x0000000140C205C0
};

// Builds an empty name, wraps it as the optional the resolver takes, and returns the resolver's result.
// 0x0000000140C20E40
Result_140C20E40 sub_0000000140C20E40()
{
    String_140085BF0 tName;
    sub_0000000140085BF0(&tName, "");
    Optional_140C20E40 tOptional(static_cast<String_140085BF0&&>(tName));
    return tOptional.sub_0000000140C205C0();
}
