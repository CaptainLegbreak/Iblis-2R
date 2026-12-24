// Returns an empty 16-byte pair; a member function returns a class through rdx.

struct sub_00000001409AAC70_Pair
{
    void* pFirst;                   // +0x00
    void* pSecond;                  // +0x08
};

class sub_00000001409AAC70_Owner
{
public:
    sub_00000001409AAC70_Pair Get() const;
};

// 0x00000001409AAC70
sub_00000001409AAC70_Pair sub_00000001409AAC70_Owner::Get() const
{
    return {};
}
