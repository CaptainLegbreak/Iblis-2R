// Fog platform services: flag bit 4 of the state 0x1409EEC10 returns.

struct sub_00000001409FC300_State
{
    unsigned char nBits0 : 4;                        // +0x00 bits 0-3
    bool bFlag : 1;                                  // +0x00 bit 4
};

sub_00000001409FC300_State* sub_00000001409EEC10(void* pObject);   // 0x00000001409EEC10

// 0x00000001409FC300
bool sub_00000001409FC300(void* pObject)
{
    return sub_00000001409EEC10(pObject)->bFlag;
}
