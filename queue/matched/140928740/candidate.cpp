#include <cstring>

struct sub_0000000140928740_Value
{
    int nType;
    unsigned char aData[10];
};
class sub_0000000140928740_Owner { public: sub_0000000140928740_Value GetValue(); };

// 0x0000000140928740
sub_0000000140928740_Value sub_0000000140928740_Owner::GetValue()
{
    sub_0000000140928740_Value value;
    memset(value.aData, 0, sizeof(value.aData));
    value.nType = 1;
    value.aData[0] = (*(unsigned char**)((char*)this + 0x158))[0x6C];
    return value;
}
