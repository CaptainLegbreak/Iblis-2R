// Returns a copy of the 16-byte value at +0x30; a member function returns a class through rdx.

struct sub_0000000140E22320_Value
{
    void* pFirst;                   // +0x00
    void* pSecond;                  // +0x08
};

class sub_0000000140E22320_Owner
{
public:
    sub_0000000140E22320_Value Get() const;

    char unk0x00[0x30];
    sub_0000000140E22320_Value m_value;   // +0x30
};

// 0x0000000140E22320
sub_0000000140E22320_Value sub_0000000140E22320_Owner::Get() const
{
    return m_value;
}
