// Returns a copy of the 8-byte value the argument refers to; a member function returns a class through rdx.

struct sub_000000014029DD20_Value
{
    void* pValue;                   // +0x00
};

class sub_000000014029DD20_Owner
{
public:
    sub_000000014029DD20_Value Get(const sub_000000014029DD20_Value& value) const;
};

// 0x000000014029DD20
sub_000000014029DD20_Value sub_000000014029DD20_Owner::Get(const sub_000000014029DD20_Value& value) const
{
    return value;
}
