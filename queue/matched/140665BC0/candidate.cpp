// Returns an 8-byte value set to null; a member function returns a class through rdx.

struct sub_0000000140665BC0_Value
{
    void* pValue;                   // +0x00
};

class sub_0000000140665BC0_Owner
{
public:
    sub_0000000140665BC0_Value Get() const;
};

// 0x0000000140665BC0
sub_0000000140665BC0_Value sub_0000000140665BC0_Owner::Get() const
{
    return { nullptr };
}
