// Returns a copy of the 16-byte value the argument refers to; a member function returns a class through rdx.

struct sub_000000014030DF20_Value
{
    void* pFirst;                   // +0x00
    void* pSecond;                  // +0x08
};

class sub_000000014030DF20_Owner
{
public:
    sub_000000014030DF20_Value Get(const sub_000000014030DF20_Value& value) const;
};

// 0x000000014030DF20
sub_000000014030DF20_Value sub_000000014030DF20_Owner::Get(const sub_000000014030DF20_Value& value) const
{
    return value;
}
