#include <cstring>

struct sub_000000014092BD00_Value
{
    int nType;
    unsigned char aData[10];
};
class sub_000000014092BD00_Owner { public: sub_000000014092BD00_Value GetValue(); };

// 0x000000014092BD00
sub_000000014092BD00_Value sub_000000014092BD00_Owner::GetValue()
{
    sub_000000014092BD00_Value value;
    memset(value.aData, 0, sizeof(value.aData));
    value.nType = 1;
    value.aData[0] = (*(unsigned char**)((char*)this + 0x38))[0x6C];
    return value;
}
