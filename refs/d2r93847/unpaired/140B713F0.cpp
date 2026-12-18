struct sub_0000000140B713F0_Self
{
    char _unk0x00[0x18];
    void* pHandle;                                   // +0x18
    char _unk0x20[0x20];
    bool bPending;                                   // +0x40
};

void sub_0000000140B715F0(sub_0000000140B713F0_Self* pSelf);   // 0x0000000140B715F0

// 0x0000000140B713F0
bool sub_0000000140B713F0(sub_0000000140B713F0_Self* pSelf)
{
    if (pSelf->bPending)
    {
        sub_0000000140B715F0(pSelf);
        pSelf->bPending = false;
    }

    return pSelf->pHandle != nullptr;
}
