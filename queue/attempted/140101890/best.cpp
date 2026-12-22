extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct Timing_140101890
{
    char unk0x00[0x20];
    unsigned int nSentTick;                 // 0x20
    unsigned int nRoundTrip;                // 0x24
    char unk0x28[0x2C - 0x28];
    unsigned int nSamples;                  // 0x2C
    unsigned int nAverage;                  // 0x30
    unsigned int aValues[8];                // 0x34
    int nPending;                           // 0x54
};

#pragma pack(push, 1)
struct Packet_140101890
{
    unsigned char nType;                    // 0x00
    unsigned int aValues[8];                // 0x01
};
#pragma pack(pop)

extern Timing_140101890* g_0000000141E11688;   // 0x0000000141E11688

// Takes the server's timing reply: copies its eight values, stamps the time, and keeps a running average of the
// round trip over the first ten samples.
// 0x0000000140101890
void sub_0000000140101890(Packet_140101890* pPacket)
{
    g_0000000141E11688->nPending = 0;
    g_0000000141E11688->aValues[0] = pPacket->aValues[0];
    g_0000000141E11688->aValues[1] = pPacket->aValues[1];
    g_0000000141E11688->aValues[2] = pPacket->aValues[2];
    g_0000000141E11688->aValues[3] = pPacket->aValues[3];
    g_0000000141E11688->aValues[4] = pPacket->aValues[4];
    g_0000000141E11688->aValues[5] = pPacket->aValues[5];
    g_0000000141E11688->aValues[6] = pPacket->aValues[6];
    g_0000000141E11688->aValues[7] = pPacket->aValues[7];
    g_0000000141E11688->aValues[4] = GetTickCount();
    g_0000000141E11688->nRoundTrip = GetTickCount() - g_0000000141E11688->nSentTick;
    unsigned int nSamples = g_0000000141E11688->nSamples;
    if (nSamples < 10)
    {
        unsigned int nTotal = nSamples * g_0000000141E11688->nAverage;
        g_0000000141E11688->nSamples = nSamples + 1;
        g_0000000141E11688->nAverage = (g_0000000141E11688->nRoundTrip + nTotal) / g_0000000141E11688->nSamples;
    }
}
