// Returns a copy of the 8-byte value at +0x10 of the argument; a member function returns a class through rdx.

struct sub_00000001409B7FD0_Value
{
    void* pValue;                   // +0x00
};

struct sub_00000001409B7FD0_Object
{
    char unk0x00[0x10];
    sub_00000001409B7FD0_Value value;   // +0x10
};

class sub_00000001409B7FD0_Owner
{
public:
    sub_00000001409B7FD0_Value Get(const sub_00000001409B7FD0_Object* pObject) const;
};

// 0x00000001409B7FD0
sub_00000001409B7FD0_Value sub_00000001409B7FD0_Owner::Get(const sub_00000001409B7FD0_Object* pObject) const
{
    return pObject->value;
}
