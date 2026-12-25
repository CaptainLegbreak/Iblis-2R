struct String_140488DA0
{
    String_140488DA0(String_140488DA0&& other);   // 0x0000000140488DA0
    char aUnknown00[0x58];
};
struct String_14007E1A0
{
    String_14007E1A0(String_14007E1A0&& other);   // 0x000000014007E1A0
    char aUnknown00[0x30];
};

struct Entry_14063F090
{
    String_140488DA0 sFirst;                 // 0x00
    String_140488DA0 sSecond;                // 0x58
    String_14007E1A0 sThird;                 // 0xB0
    bool bE0;                               // 0xE0
    int nE4;                                // 0xE4
    int nE8;                                // 0xE8
    int nEC;                                // 0xEC
    bool bF0;                               // 0xF0
    bool bF1;
    bool bF2;
    bool bF3;
    bool bF4;
    bool bF5;
    bool bF6;
    bool bF7;
    int nF8;                                // 0xF8
    int nFC;                                // 0xFC

    __declspec(noinline) Entry_14063F090(Entry_14063F090&& other);
};

// Moves an entry: its three strings and the plain values.
// 0x000000014063F090
Entry_14063F090::Entry_14063F090(Entry_14063F090&& other) = default;
