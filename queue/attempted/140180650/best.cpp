struct Message
{
    int n0;                                 // 0x00
    int nType;                              // 0x04
    int n8;                                 // 0x08
    int nState;                             // 0x0C
};

extern volatile bool g_0000000141EDADDD;   // 0x0000000141EDADDD

static __forceinline bool Pick(bool b, int n)
{
    if (n == 2)
        return true;
    return b;
}

// 0x0000000140180650
void sub_0000000140180650(const Message* pMessage)
{
    if (pMessage && pMessage->nType == 318)
    {
        g_0000000141EDADDD = Pick(g_0000000141EDADDD, pMessage->nState);
    }
}
