struct Unk140538EB0Entry
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
};

struct Unk140538EB0
{
    char unk0x00[0x38];
    Unk140538EB0Entry* pBegin;              // 0x38
    Unk140538EB0Entry* pEnd;                // 0x40

    void RemoveAt(unsigned __int64 nIndex);
};

// 0x0000000140538EB0
void Unk140538EB0::RemoveAt(unsigned __int64 nIndex)
{
    const Unk140538EB0Entry tLast = pEnd[-1];
    pBegin[nIndex] = tLast;
    --pEnd;
}
