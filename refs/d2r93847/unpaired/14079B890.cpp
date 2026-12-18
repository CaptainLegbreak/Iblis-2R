struct D2SkillsManager
{
    char _unk0x00[0x548];
    char tState548[0x8];                             // +0x548
};

D2SkillsManager* sub_0000000140362360();   // 0x0000000140362360
void sub_000000014008FFD0(void* pState, bool* pValue);   // 0x000000014008FFD0

// 0x000000014079B890
void sub_000000014079B890()
{
    bool bValue = false;
    sub_000000014008FFD0(sub_0000000140362360()->tState548, &bValue);
}
