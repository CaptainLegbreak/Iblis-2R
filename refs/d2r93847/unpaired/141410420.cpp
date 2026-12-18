// True when 0x141428F50 returns nothing and both flags (+0x52, +0x50) are clear. Written from the disassembly.

struct sub_0000000141410420_Self
{
    char _unk0x00[0x50];
    bool bFirst;                                     // +0x50
    char _unk0x51[0x1];
    bool bSecond;                                    // +0x52
};

void* sub_0000000141428F50(sub_0000000141410420_Self* pSelf);   // 0x0000000141428F50
// iblis: differs the result is tested here (rax); the verified caller ignored it

// 0x0000000141410420
bool sub_0000000141410420(sub_0000000141410420_Self* pSelf)
{
    if (!sub_0000000141428F50(pSelf) && !pSelf->bSecond && !pSelf->bFirst)
    {
        return true;
    }

    return false;
}
