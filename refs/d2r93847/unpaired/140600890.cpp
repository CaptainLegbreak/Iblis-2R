unsigned int sub_00000001413809E0();   // 0x00000001413809E0
// iblis: differs the result is read (zero-extended and added to a base pointer)
extern char* g_00000001432EF890;   // 0x00000001432EF890

// 0x0000000140600890
char* sub_0000000140600890()
{
    if (g_00000001432EF890)
    {
        return g_00000001432EF890 + sub_00000001413809E0();
    }

    return nullptr;
}
