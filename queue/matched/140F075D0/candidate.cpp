// A pair of values whose copy starts from empty and then takes the other's values, second first.
struct Pair_140F075D0
{
    unsigned long long nFirst;
    unsigned long long nSecond;

    Pair_140F075D0(const Pair_140F075D0& tOther) : nFirst(0), nSecond(0)
    {
        nSecond = tOther.nSecond;
        nFirst = tOther.nFirst;
    }
};

// The tail member; its own copy is not reconstructed yet, only that it starts 8-aligned at 0x78.
struct alignas(8) Tail_140F075D0
{
    Tail_140F075D0(const Tail_140F075D0& tOther);   // 0x0000000140F07550
};

struct Record_140F075D0
{
    int n00;                                // 0x00
    Pair_140F075D0 t08;                     // 0x08
    Pair_140F075D0 t18;                     // 0x18
    Pair_140F075D0 t28;                     // 0x28
    Pair_140F075D0 t38;                     // 0x38
    unsigned long long n48;                 // 0x48
    int n50;                                // 0x50
    unsigned long long n58;                 // 0x58
    unsigned long long n60;                 // 0x60
    unsigned long long n68;                 // 0x68
    int n70;                                // 0x70
    Tail_140F075D0 t78;                     // 0x78

    Record_140F075D0(const Record_140F075D0& tOther);
};

// The member-wise copy.
// 0x0000000140F075D0
Record_140F075D0::Record_140F075D0(const Record_140F075D0& tOther) = default;
