// Returns a copy of the 16-byte value at +0x30; a member function returns a class through rdx.

struct sub_0000000140EA65F0_Value
{
    void* pFirst;                   // +0x00
    void* pSecond;                  // +0x08
};

class sub_0000000140EA65F0_Owner
{
public:
    sub_0000000140EA65F0_Value Get() const;

    char unk0x00[0x30];
    sub_0000000140EA65F0_Value m_value;   // +0x30
};

// 0x0000000140EA65F0
sub_0000000140EA65F0_Value sub_0000000140EA65F0_Owner::Get() const
{
    return m_value;
}
