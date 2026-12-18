// Fog platform services: the first flag bit of the state 0x1409EEC10 returns.

struct sub_00000001409FC2E0_State
{
    bool bFlag : 1;                                  // +0x00 bit 0
};

sub_00000001409FC2E0_State* sub_00000001409EEC10(void* pObject);   // 0x00000001409EEC10

// 0x00000001409FC2E0
bool sub_00000001409FC2E0(void* pObject)
{
    return sub_00000001409EEC10(pObject)->bFlag;
}
