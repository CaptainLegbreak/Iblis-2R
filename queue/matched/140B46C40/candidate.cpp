// Returns a pair of the argument and the owner itself; a member function returns a class through rdx.

class sub_0000000140B46C40_Owner;

struct sub_0000000140B46C40_Value
{
    int nValue;                     // +0x00
    sub_0000000140B46C40_Owner* pOwner;   // +0x08
};

class sub_0000000140B46C40_Owner
{
public:
    sub_0000000140B46C40_Value Make(int nValue);
};

// 0x0000000140B46C40
sub_0000000140B46C40_Value sub_0000000140B46C40_Owner::Make(int nValue)
{
    return { nValue, this };
}
