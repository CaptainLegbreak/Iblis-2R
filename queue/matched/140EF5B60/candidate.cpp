// Returns the name record for "sampler data curve"; a member function returns a class through rdx.

struct sub_0000000140EF5B60_Name
{
    void* pOwner;                   // +0x00
    const char* szName;             // +0x08
    int nLength;                    // +0x10
};

class sub_0000000140EF5B60_Owner
{
public:
    sub_0000000140EF5B60_Name GetName() const;
};

// 0x0000000140EF5B60
sub_0000000140EF5B60_Name sub_0000000140EF5B60_Owner::GetName() const
{
    return { nullptr, "sampler data curve", 18 };
}
