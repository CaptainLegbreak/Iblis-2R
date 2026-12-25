struct String_14007A040
{
    char aUnknown00[0x18];
    char aBuffer[0x18];                     // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
// A string with an inline buffer. Its move assignment is the same code for every buffer size.
template <int nInline>
struct String_140B8A8E0
{
    char aUnknown00[0x18];
    char aBuffer[nInline];                  // 0x18

    __forceinline String_140B8A8E0& operator=(String_140B8A8E0&& other)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(reinterpret_cast<String_14007A040&>(other));
        return *this;
    }
};

struct Entry_140B8A8E0
{
    String_140B8A8E0<0x40> sFirst;          // 0x00
    String_140B8A8E0<0x40> sSecond;         // 0x58
    String_140B8A8E0<0x18> sThird;          // 0xB0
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

    __declspec(noinline) Entry_140B8A8E0& operator=(Entry_140B8A8E0&& other);
};

// Move assignment of an entry: its three strings and the plain values.
// 0x0000000140B8A8E0
Entry_140B8A8E0& Entry_140B8A8E0::operator=(Entry_140B8A8E0&& other) = default;
