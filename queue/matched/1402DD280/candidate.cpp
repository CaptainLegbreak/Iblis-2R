// Returns an 8-byte value set to -1 (an invalid id); a member function returns a class through rdx.

struct sub_00000001402DD280_Value
{
    long long nValue;               // +0x00
};

class sub_00000001402DD280_Owner
{
public:
    sub_00000001402DD280_Value Get() const;
};

// 0x00000001402DD280
sub_00000001402DD280_Value sub_00000001402DD280_Owner::Get() const
{
    return { -1 };
}
