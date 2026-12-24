#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Head_140533B80
{
    unsigned long long aValues[4];              // 0x00
};

// A string with a 128-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_140533B80
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[0x80];                         // 0x18

    Inner_140533B80(Inner_140533B80&& tOther);   // 0x0000000140488300
    ~Inner_140533B80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector3_140533AF0
{
    float x;                                    // 0x00
    float y;                                    // 0x04
    float z;                                    // 0x08
};

// A 0xE0-byte record.
struct Object_140533AF0
{
    Head_140533B80 tHead;                       // 0x00
    void* p20;                                  // 0x20
    Inner_140533B80 tInner;                     // 0x28
    Vector3_140533AF0 tFirst;                   // 0xC0
    Vector3_140533AF0 tSecond;                  // 0xCC
    int nD8;                                    // 0xD8

    Object_140533AF0(Object_140533AF0&& o) = default;
};
Object_140533AF0* sub_0000000140533AF0(Object_140533AF0* pThis, Object_140533AF0* pOther);   // 0x0000000140533AF0

struct Owner_1405304B0
{
    char unknown0x00[0x38];
    Object_140533AF0* pBegin;                   // 0x38
    Object_140533AF0* pEnd;                     // 0x40

    void sub_00000001405304B0(unsigned long long nIndex);
};

// Removes a record by moving the last one into its place.
// 0x00000001405304B0
void Owner_1405304B0::sub_00000001405304B0(unsigned long long nIndex)
{
    Object_140533AF0 tLast(std::move(pEnd[-1]));
    sub_0000000140533AF0(&pBegin[nIndex], &tLast);
    pEnd[-1].~Object_140533AF0();
    --pEnd;
}
