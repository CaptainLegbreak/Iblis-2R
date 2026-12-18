// Fog platform services: the block at +0x98 of the state 0x1409EEC10 returns.

struct sub_00000001409EEC10_State
{
    char _unk0x00[0x98];
    char tBlock98;                                   // +0x98
};

sub_00000001409EEC10_State* sub_00000001409EEC10(void* pObject);   // 0x00000001409EEC10

// 0x00000001409FC1A0
void* sub_00000001409FC1A0(void* pObject)
{
    return &sub_00000001409EEC10(pObject)->tBlock98;
}
