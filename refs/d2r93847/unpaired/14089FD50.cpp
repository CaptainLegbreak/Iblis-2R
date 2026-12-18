struct sub_000000014089FD50_Panel
{
    char _unk0x00[0xC8];
    void* pChild;                                    // +0xC8
};

bool sub_00000001408697F0(void* pChild);   // 0x00000001408697F0

// 0x000000014089FD50
bool sub_000000014089FD50(sub_000000014089FD50_Panel* pPanel)
{
    return pPanel->pChild && sub_00000001408697F0(pPanel->pChild);
}
