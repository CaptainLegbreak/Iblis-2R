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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14007A040
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char aBuffer[0xA0];             // 0x18

    __declspec(noalias) String_14007A040(String_14007A040&& other) noexcept;   // 0x000000014025D300
    __declspec(noalias) void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    __forceinline ~String_14007A040()
    {
        if (nCapacity >= 0)
        {
            void* p = *static_cast<void* volatile*>(&pData);
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Inner_1404B0A80
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char aBuffer[0x40];             // 0x18

    __declspec(noalias) Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    __forceinline ~Inner_1404B0A80()
    {
        if (nCapacity >= 0)
        {
            void* p = *static_cast<void* volatile*>(&pData);
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Vector3_1406952D0
{
    float x;
    float y;
    float z;
};

struct Object_1406952D0
{
    String_14007A040 tFirst;        // 0x000
    Inner_1404B0A80 tSecond;        // 0x0B8
    Vector3_1406952D0 t110;         // 0x110
    int n11C;                       // 0x11C
    bool b120;                      // 0x120

    __forceinline Object_1406952D0(Object_1406952D0&& other)
        : tFirst(static_cast<String_14007A040&&>(other.tFirst)), tSecond(static_cast<Inner_1404B0A80&&>(other.tSecond)), t110(other.t110),
          n11C(other.n11C), b120(other.b120)
    {
    }
    __forceinline Object_1406952D0& operator=(Object_1406952D0&& other)
    {
        tFirst.MoveFrom(other.tFirst);
        reinterpret_cast<String_14007A040&>(tSecond).MoveFrom(reinterpret_cast<String_14007A040&>(other.tSecond));
        t110 = other.t110;
        n11C = other.n11C;
        b120 = other.b120;
        return *this;
    }
};
struct Object_140695BB0;
Object_140695BB0* sub_0000000140695BB0(Object_140695BB0* pThis, const Object_140695BB0* pOther);   // 0x0000000140695BB0

struct Pool_1406952D0
{
    char unk0x00[0x38];
    Object_1406952D0* pElements;    // 0x38
};

// 0x00000001406952D0
void sub_00000001406952D0(Pool_1406952D0* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Object_1406952D0& tA = pPool->pElements[nIndexA];
    Object_1406952D0& tB = pPool->pElements[nIndexB];
    Object_1406952D0 tTmp(static_cast<Object_1406952D0&&>(tA));
    sub_0000000140695BB0(reinterpret_cast<Object_140695BB0*>(&tA), reinterpret_cast<Object_140695BB0*>(&tB));
    tB = static_cast<Object_1406952D0&&>(tTmp);
}
