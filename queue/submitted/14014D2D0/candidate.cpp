// Writes the auxiliary Battle.net address again when the current state outranks the one the stored address stands for.
int sub_00000001400A3C50(const char* szBuffer, const char* szFormat, ...);   // 0x00000001400A3C50
int sub_00000001400E7D40(char* pBuffer, const char* pFormat, ...);   // 0x00000001400E7D40
bool sub_00000001407CC450(int nValue);   // 0x00000001407CC450
bool sub_00000001407CC970(const char* szName, char* szBuffer, unsigned int nBufferSize);   // 0x00000001407CC970
bool sub_00000001407CCAD0(const char* szName, const char* szValue);   // 0x00000001407CCAD0

struct Slot_14014D2D0
{
    int nState;                             // 0x00
    char unk0x04[0x14];
};
extern Slot_14014D2D0 g_00000001419E7690[];   // 0x00000001419E7690

static __forceinline unsigned char RankOfAddress(unsigned int nLast)
{
    if (nLast & 1)
        return 7;
    if (nLast & 0x80)
        return 6;
    if (nLast & 0x10)
        return 5;
    if (nLast & 8)
        return 4;
    if (nLast & 0x40)
        return 3;
    return (nLast & 4) ? 2 : 1;
}
static __forceinline unsigned char RankOfState(int nState)
{
    switch (nState)
    {
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
    case 6:
        return 5;
    case 7:
        return 7;
    default:
        return 1;
    }
}

// 0x000000014014D2D0
void sub_000000014014D2D0(int nSlot)
{
    unsigned int n = 0x22;
    unsigned int nLast = n;
    const int nState = g_00000001419E7690[nSlot].nState;
    char szAddress[100];
    unsigned char nOld;
    if (sub_00000001407CC970("Aux Battle.net", szAddress, sizeof(szAddress)))
    {
        unsigned int n1, n2, n3;
        sub_00000001400A3C50(szAddress, "%u.%u.%u.%u", &n1, &n2, &n3, &nLast);
        nOld = RankOfAddress(nLast);
    }
    else
        nOld = (unsigned char)n;
    const unsigned char nNew = RankOfState(nState);
    if (nNew > nOld)
    {
        switch (nNew)
        {
        case 2:
            n = 0x26;
            break;
        case 3:
            n = 0x62;
            break;
        case 4:
            n = 0x2A;
            break;
        case 5:
            n = 0xB2;
            break;
        case 7:
            n = 0x23;
            break;
        }
        nLast = n;
        sub_00000001400E7D40(szAddress, "%d.%d.%d.%d", 0xD8, 0x94, 0xF6, n);
        sub_00000001407CCAD0("Aux Battle.net", szAddress);
        sub_00000001407CC450(0);
    }
}
