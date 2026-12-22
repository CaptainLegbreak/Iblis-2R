#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Head_1405A24B0
{
    unsigned long long aValues[4];              // 0x00
};

// A string with a 128-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1405A24B0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[0x80];                         // 0x18

    Inner_1405A24B0(Inner_1405A24B0&& tOther);   // 0x00000001404D4A20
    ~Inner_1405A24B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector3_1405A2420
{
    float x;                                    // 0x00
    float y;                                    // 0x04
    float z;                                    // 0x08
};

// A 0xE0-byte record.
struct Object_1405A2420
{
    Head_1405A24B0 tHead;                       // 0x00
    void* p20;                                  // 0x20
    Inner_1405A24B0 tInner;                     // 0x28
    Vector3_1405A2420 tFirst;                   // 0xC0
    Vector3_1405A2420 tSecond;                  // 0xCC
    int nD8;                                    // 0xD8

    Object_1405A2420(Object_1405A2420&& o) = default;
};
Object_1405A2420* sub_00000001405A2420(Object_1405A2420* pThis, Object_1405A2420* pOther);   // 0x00000001405A2420

struct Owner_14059EDE0
{
    char unknown0x00[0x38];
    Object_1405A2420* pBegin;                   // 0x38
    Object_1405A2420* pEnd;                     // 0x40

    void sub_000000014059EDE0(unsigned long long nIndex);
};

// Removes a record by moving the last one into its place.
// 0x000000014059EDE0
void Owner_14059EDE0::sub_000000014059EDE0(unsigned long long nIndex)
{
    Object_1405A2420 tLast(std::move(pEnd[-1]));
    sub_00000001405A2420(&pBegin[nIndex], &tLast);
    pEnd[-1].~Object_1405A2420();
    --pEnd;
}
