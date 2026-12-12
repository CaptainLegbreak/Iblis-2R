// Returns a pair of the argument and the owner itself; a member function returns a class through rdx.

class sub_0000000140BC0F80_Owner;

struct sub_0000000140BC0F80_Value
{
    int nValue;                     // +0x00
    sub_0000000140BC0F80_Owner* pOwner;   // +0x08
};

class sub_0000000140BC0F80_Owner
{
public:
    sub_0000000140BC0F80_Value Make(int nValue);
};

// 0x0000000140BC0F80
sub_0000000140BC0F80_Value sub_0000000140BC0F80_Owner::Make(int nValue)
{
    return { nValue, this };
}
