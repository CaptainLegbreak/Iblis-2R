// Writes the auxiliary Battle.net address again when the current state outranks the one the stored address stands for.
int sub_0000000140093350(const char* szBuffer, const char* szFormat, ...);   // 0x0000000140093350
int sub_00000001400D0630(char* pBuffer, const char* pFormat, ...);   // 0x00000001400D0630
bool sub_000000014075B530(int nValue);   // 0x000000014075B530
bool sub_000000014075BA50(const char* szName, char* szBuffer, unsigned int nBufferSize);   // 0x000000014075BA50
bool sub_000000014075BBB0(const char* szName, const char* szValue);   // 0x000000014075BBB0

struct Slot_140122040
{
    int nState;                             // 0x00
    char unk0x04[0x14];
};
extern Slot_140122040 g_00000001418F8630[];   // 0x00000001418F8630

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

// 0x0000000140122040
void sub_0000000140122040(int nSlot)
{
    unsigned int n = 0x22;
    unsigned int nLast = n;
    const int nState = g_00000001418F8630[nSlot].nState;
    char szAddress[100];
    unsigned char nOld;
    if (sub_000000014075BA50("Aux Battle.net", szAddress, sizeof(szAddress)))
    {
        unsigned int n1, n2, n3;
        sub_0000000140093350(szAddress, "%u.%u.%u.%u", &n1, &n2, &n3, &nLast);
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
        sub_00000001400D0630(szAddress, "%d.%d.%d.%d", 0xD8, 0x94, 0xF6, n);
        sub_000000014075BBB0("Aux Battle.net", szAddress);
        sub_000000014075B530(0);
    }
}
