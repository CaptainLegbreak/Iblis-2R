struct Unk1409533A0Info
{
    char unk0x00[0x119];
    unsigned char nKind;                    // 0x119
};

struct Unk1409C5FB0Context
{
    char unk0x00[0x08];
    Unk1409533A0Info*** pppInfo;            // 0x08
};

bool sub_00000001409533D0(void* p1, void* p2, Unk1409C5FB0Context* pContext, void* p4);   // 0x00000001409533D0
bool sub_0000000140953740(void* p1, void* p2, Unk1409C5FB0Context* pContext, void* p4);   // 0x0000000140953740

// 0x00000001409533A0
bool sub_00000001409533A0(void* p1, void* p2, Unk1409C5FB0Context* pContext, void* p4)
{
    switch ((**pContext->pppInfo)->nKind)
    {
    case 0:
        return sub_00000001409533D0(p1, p2, pContext, p4);
    case 1:
        return sub_0000000140953740(p1, p2, pContext, p4);
    }
    return false;
}
