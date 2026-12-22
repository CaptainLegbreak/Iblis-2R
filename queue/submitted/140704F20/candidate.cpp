// Swaps two components of an EnTT storage: two names, a vector of three floats and two more plain fields.
// Not original, two devices for what LTCG knew: noalias on the string functions (they touch nothing but their strings), and
// the volatile read of a string's storage in the destructors (read before the allocator is fetched).

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140088E90
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char aBuffer[0xA0];             // 0x18

    __declspec(noalias) String_140088E90(String_140088E90&& other) noexcept;   // 0x00000001402A5050
    __declspec(noalias) void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
    __forceinline ~String_140088E90()
    {
        if (nCapacity >= 0)
        {
            void* p = *static_cast<void* volatile*>(&pData);
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Inner_14051EDB0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char aBuffer[0x40];             // 0x18

    __declspec(noalias) Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    __forceinline ~Inner_14051EDB0()
    {
        if (nCapacity >= 0)
        {
            void* p = *static_cast<void* volatile*>(&pData);
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Vector3_140704F20
{
    float x;
    float y;
    float z;
};

struct Object_140704F20
{
    String_140088E90 tFirst;        // 0x000
    Inner_14051EDB0 tSecond;        // 0x0B8
    Vector3_140704F20 t110;         // 0x110
    int n11C;                       // 0x11C
    bool b120;                      // 0x120

    __forceinline Object_140704F20(Object_140704F20&& other)
        : tFirst(static_cast<String_140088E90&&>(other.tFirst)), tSecond(static_cast<Inner_14051EDB0&&>(other.tSecond)), t110(other.t110),
          n11C(other.n11C), b120(other.b120)
    {
    }
    __forceinline Object_140704F20& operator=(Object_140704F20&& other)
    {
        tFirst.MoveFrom(other.tFirst);
        reinterpret_cast<String_140088E90&>(tSecond).MoveFrom(reinterpret_cast<String_140088E90&>(other.tSecond));
        t110 = other.t110;
        n11C = other.n11C;
        b120 = other.b120;
        return *this;
    }
};
struct Object_140705800;
Object_140705800* sub_0000000140705800(Object_140705800* pThis, const Object_140705800* pOther);   // 0x0000000140705800

struct Pool_140704F20
{
    char unk0x00[0x38];
    Object_140704F20* pElements;    // 0x38
};

// 0x0000000140704F20
void sub_0000000140704F20(Pool_140704F20* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Object_140704F20& tA = pPool->pElements[nIndexA];
    Object_140704F20& tB = pPool->pElements[nIndexB];
    Object_140704F20 tTmp(static_cast<Object_140704F20&&>(tA));
    sub_0000000140705800(reinterpret_cast<Object_140705800*>(&tA), reinterpret_cast<Object_140705800*>(&tB));
    tB = static_cast<Object_140704F20&&>(tTmp);
}
