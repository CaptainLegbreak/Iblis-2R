struct Unk140538D40Entry
{
    char unk0x00[0x20];
    bool bActive;                           // 0x20
    char unk0x21[0x30 - 0x21];
};

struct Unk140538D40
{
    char unk0x00[0x38];
    Unk140538D40Entry* pBegin;              // 0x38
    Unk140538D40Entry* pEnd;                // 0x40

    void Clear();
};

// 0x0000000140538D40
void Unk140538D40::Clear()
{
    Unk140538D40Entry* const pLast = pEnd;
    for (Unk140538D40Entry* pEntry = pBegin; pEntry != pLast; ++pEntry)
        pEntry->bActive = false;
    pEnd = pBegin;
}
