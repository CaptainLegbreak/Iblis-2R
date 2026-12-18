// The value (+0x08) of the header attribute "compression" (0x141264D80 looks it up by name).

struct sub_0000000141264D80_Attribute
{
    void* pVTable;                                   // +0x00
    char tValue;                                     // +0x08
};

sub_0000000141264D80_Attribute* sub_0000000141264D80(void* pHeader, const char* szName);   // 0x0000000141264D80

// 0x0000000141265B70
void* sub_0000000141265B70(void* pHeader)
{
    return &sub_0000000141264D80(pHeader, "compression")->tValue;
}
