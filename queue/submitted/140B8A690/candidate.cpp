struct String_140488540
{
    String_140488540(String_140488540&& other);   // 0x0000000140488540
    char aUnknown00[0x58];
};
struct String_140876550
{
    String_140876550(String_140876550&& other);   // 0x0000000140876550
    char aUnknown00[0x30];
};

struct Entry_140B8A690
{
    String_140488540 sFirst;                 // 0x00
    String_140488540 sSecond;                // 0x58
    String_140876550 sThird;                 // 0xB0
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

    __declspec(noinline) Entry_140B8A690(Entry_140B8A690&& other);
};

// Moves an entry: its three strings and the plain values.
// 0x0000000140B8A690
Entry_140B8A690::Entry_140B8A690(Entry_140B8A690&& other) = default;
