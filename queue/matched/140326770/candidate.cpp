// Returns an 8-byte value set to -1 (an invalid id); a member function returns a class through rdx.

struct sub_0000000140326770_Value
{
    long long nValue;               // +0x00
};

class sub_0000000140326770_Owner
{
public:
    sub_0000000140326770_Value Get() const;
};

// 0x0000000140326770
sub_0000000140326770_Value sub_0000000140326770_Owner::Get() const
{
    return { -1 };
}
