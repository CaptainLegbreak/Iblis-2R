// Returns a copy of the 16-byte value the argument refers to; a member function returns a class through rdx.

struct sub_00000001402C4E70_Value
{
    void* pFirst;                   // +0x00
    void* pSecond;                  // +0x08
};

class sub_00000001402C4E70_Owner
{
public:
    sub_00000001402C4E70_Value Get(const sub_00000001402C4E70_Value& value) const;
};

// 0x00000001402C4E70
sub_00000001402C4E70_Value sub_00000001402C4E70_Owner::Get(const sub_00000001402C4E70_Value& value) const
{
    return value;
}
