#include <cstring>

struct sub_00000001409288A0_Value
{
    int nType;
    unsigned char aData[10];
};
class sub_00000001409288A0_Owner { public: sub_00000001409288A0_Value GetValue(); };

// 0x00000001409288A0
sub_00000001409288A0_Value sub_00000001409288A0_Owner::GetValue()
{
    sub_00000001409288A0_Value value;
    memset(value.aData, 0, sizeof(value.aData));
    value.nType = 1;
    value.aData[0] = (*(unsigned char**)((char*)this + 0x28))[0x6C];
    return value;
}
