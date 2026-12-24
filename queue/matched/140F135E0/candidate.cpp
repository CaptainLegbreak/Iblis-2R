// A pair of values whose copy starts from empty and then takes the other's values, second first.
struct Pair_140F135E0
{
    unsigned long long nFirst;
    unsigned long long nSecond;

    Pair_140F135E0(const Pair_140F135E0& tOther) : nFirst(0), nSecond(0)
    {
        nSecond = tOther.nSecond;
        nFirst = tOther.nFirst;
    }
};

// A 16-byte value copied as one block.
struct Block16_140F135E0
{
    unsigned long long nFirst;
    unsigned long long nSecond;
};

// The tail member; its own copy is not reconstructed yet, only that it starts 8-aligned at 0x80.
struct alignas(8) Tail_140F135E0
{
    Tail_140F135E0(const Tail_140F135E0& tOther);   // 0x0000000140E83220
};

struct Record_140F135E0
{
    int n00;                                // 0x00
    Pair_140F135E0 t08;                     // 0x08
    Pair_140F135E0 t18;                     // 0x18
    Pair_140F135E0 t28;                     // 0x28
    Pair_140F135E0 t38;                     // 0x38
    unsigned long long n48;                 // 0x48
    int n50;                                // 0x50
    unsigned long long n58;                 // 0x58
    unsigned long long n60;                 // 0x60
    Block16_140F135E0 t68;                  // 0x68
    unsigned long long n78;                 // 0x78
    Tail_140F135E0 t80;                     // 0x80

    Record_140F135E0(const Record_140F135E0& tOther);
};

// The member-wise copy.
// 0x0000000140F135E0
Record_140F135E0::Record_140F135E0(const Record_140F135E0& tOther) = default;
