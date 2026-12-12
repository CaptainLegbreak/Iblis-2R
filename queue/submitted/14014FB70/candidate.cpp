// A constructor that sets the 64-bit id to -1 and the flag at +0x08.

class sub_000000014014FB70
{
public:
    sub_000000014014FB70();

    long long m_nId;                // +0x00
    bool m_bFlag;                   // +0x08
};

// 0x000000014014FB70
sub_000000014014FB70::sub_000000014014FB70()
    : m_nId(-1), m_bFlag(true)
{
}
