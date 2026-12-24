// Constructor: three empty pointers, three counters set to 1, and seven empty tables (8 buckets, load factor 1).
struct Table_1407F0900
{
    unsigned long long nBuckets;            // 0x00
    void* pFirst;                           // 0x08
    void* pBuckets;                         // 0x10
    float fMaxLoad;                         // 0x18

    Table_1407F0900() : nBuckets(8)
    {
        pFirst = pBuckets = nullptr;
        fMaxLoad = 1.0f;
    }
};

struct Object_1407F0900
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    Table_1407F0900 t30, t50, t70, t90, tB0, tD0, tF0;

    Object_1407F0900();
};

// 0x00000001407F0900
Object_1407F0900::Object_1407F0900()
    : p08(nullptr), p10(nullptr), p18(nullptr), n20(1), n24(1), n28(1)
{
}
