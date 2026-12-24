struct Settings_077F30
{
    char pad00[0x5C];
    unsigned char n5C;              // 0x5C
};

extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

// 0x0000000140076770
bool sub_0000000140076770()
{
    if (g_0000000141D22448 != nullptr)
    {
        return g_0000000141D22448->n5C == 1;
    }
    return false;
}
