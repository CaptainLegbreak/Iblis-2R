struct sub_000000014178B990_Panel
{
    char _unk0x00[0x148];
    void* pChild;                                    // +0x148
};

bool sub_00000001417D4410(void* pChild);   // 0x00000001417D4410

// 0x000000014178B990
bool sub_000000014178B990(sub_000000014178B990_Panel* pPanel)
{
    return pPanel->pChild && sub_00000001417D4410(pPanel->pChild);
}
