// A constructor that sets the bytes at +0x00 and +0x01 to 0x30 and 0x08 (one merged 16-bit store) and clears the other members.

class sub_000000014084AD10
{
public:
    sub_000000014084AD10();

    unsigned char m_nFirstByte;     // +0x00
    unsigned char m_nSecondByte;    // +0x01
    int m_nFirst;                   // +0x04
    unsigned long long m_nSecond;   // +0x08
    int m_nThird;                   // +0x10
    unsigned long long m_nFourth;   // +0x18
    int m_nFifth;                   // +0x20
};

// 0x000000014084AD10
sub_000000014084AD10::sub_000000014084AD10()
    : m_nFirstByte(0x30), m_nSecondByte(0x08), m_nFirst(0), m_nSecond(0), m_nThird(0), m_nFourth(0), m_nFifth(0)
{
}
