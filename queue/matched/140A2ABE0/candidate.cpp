// Returns a copy of the 8-byte value at +0x10 of the argument; a member function returns a class through rdx.

struct sub_0000000140A2ABE0_Value
{
    void* pValue;                   // +0x00
};

struct sub_0000000140A2ABE0_Object
{
    char unk0x00[0x10];
    sub_0000000140A2ABE0_Value value;   // +0x10
};

class sub_0000000140A2ABE0_Owner
{
public:
    sub_0000000140A2ABE0_Value Get(const sub_0000000140A2ABE0_Object* pObject) const;
};

// 0x0000000140A2ABE0
sub_0000000140A2ABE0_Value sub_0000000140A2ABE0_Owner::Get(const sub_0000000140A2ABE0_Object* pObject) const
{
    return pObject->value;
}
