// Returns a copy of the 8-byte value the argument refers to; a member function returns a class through rdx.

struct sub_00000001402DFAF0_Value
{
    void* pValue;                   // +0x00
};

class sub_00000001402DFAF0_Owner
{
public:
    sub_00000001402DFAF0_Value Get(const sub_00000001402DFAF0_Value& value) const;
};

// 0x00000001402DFAF0
sub_00000001402DFAF0_Value sub_00000001402DFAF0_Owner::Get(const sub_00000001402DFAF0_Value& value) const
{
    return value;
}
