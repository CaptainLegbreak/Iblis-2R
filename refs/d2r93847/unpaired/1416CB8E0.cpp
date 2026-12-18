struct sub_00000001416CB8E0_Entry
{
    char _unk0x00[0xC];
    bool bActive;                                    // +0x0C
    char _unk0x0D[0x3];
};

void sub_0000000140A58F80(unsigned int* pIndex);   // 0x0000000140A58F80
extern sub_00000001416CB8E0_Entry* g_0000000143BF6578;   // 0x0000000143BF6578

// 0x00000001416CB8E0
void sub_00000001416CB8E0(void* pUnused)
{
    unsigned int nIndex;
    sub_0000000140A58F80(&nIndex);
    g_0000000143BF6578[nIndex].bActive = false;
}
