// Returns an 8-byte value set to null; a member function returns a class through rdx.

struct sub_00000001405F6280_Value
{
    void* pValue;                   // +0x00
};

class sub_00000001405F6280_Owner
{
public:
    sub_00000001405F6280_Value Get() const;
};

// 0x00000001405F6280
sub_00000001405F6280_Value sub_00000001405F6280_Owner::Get() const
{
    return { nullptr };
}
