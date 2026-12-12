// Returns an empty 16-byte pair; a member function returns a class through rdx.

struct sub_0000000140A1D880_Pair
{
    void* pFirst;                   // +0x00
    void* pSecond;                  // +0x08
};

class sub_0000000140A1D880_Owner
{
public:
    sub_0000000140A1D880_Pair Get() const;
};

// 0x0000000140A1D880
sub_0000000140A1D880_Pair sub_0000000140A1D880_Owner::Get() const
{
    return {};
}
