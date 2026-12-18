// The display scale: the value the provider 0x143561DB0 returns divided by the constant 0x141e98ac4 (96); 1.0 without a
// provider. Written from the disassembly.

typedef unsigned int (*sub_0000000141208F40_Provider)();
extern sub_0000000141208F40_Provider g_0000000143561DB0;   // 0x0000000143561DB0

// 0x0000000141208F40
float sub_0000000141208F40()
{
    if (g_0000000143561DB0)
    {
        return (float)g_0000000143561DB0() / 96.0f;
    }

    return 1.0f;
}
