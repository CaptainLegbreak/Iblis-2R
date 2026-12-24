// A constructor that sets the 64-bit id to -1 and the flag at +0x08.

class sub_0000000140124850
{
public:
    sub_0000000140124850();

    long long m_nId;                // +0x00
    bool m_bFlag;                   // +0x08
};

// 0x0000000140124850
sub_0000000140124850::sub_0000000140124850()
    : m_nId(-1), m_bFlag(true)
{
}
