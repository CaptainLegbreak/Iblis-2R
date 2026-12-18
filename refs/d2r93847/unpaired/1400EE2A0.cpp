// 0x00000001400EE2A0  Chronicle packet
// D2R-only (Chronicle): receives a Chronicle update packet. A packet identical to the last one for the same game
// (0x14008F220) is dropped unless it is a 0x3A packet; otherwise it is remembered (0x142A41380, 0x142A41580), and a
// copy is handed to 0x1401EDAA0 (by packet id), 0x1400EE360 and 0x140184180.

typedef unsigned long long size_t;
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, size_t nSize);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, size_t nSize);

extern unsigned char g_0000000142A41380[];   // 0x0000000142A41380
extern int g_0000000142A41580;   // 0x0000000142A41580
int sub_000000014008F220();   // 0x000000014008F220
void sub_00000001401EDAA0(unsigned char nPacketId);   // 0x00000001401EDAA0
void sub_00000001400EE360(unsigned char* pPacket, size_t nSize);   // 0x00000001400EE360
void sub_0000000140184180(unsigned char nPacketId, int nSize);   // 0x0000000140184180

// 0x00000001400EE2A0
void sub_00000001400EE2A0(const unsigned char* pPacket, int nSize)
{
    const int nGameId = sub_000000014008F220();
    if (!memcmp(g_0000000142A41380, pPacket, nSize) && nGameId == g_0000000142A41580 && pPacket[0] != 0x3A)
    {
        return;
    }

    memcpy(g_0000000142A41380, pPacket, nSize);
    g_0000000142A41580 = nGameId;

    unsigned char aPacket[0x200];
    memcpy(aPacket, pPacket, nSize);
    sub_00000001401EDAA0(pPacket[0]);
    sub_00000001400EE360(aPacket, nSize);
    sub_0000000140184180(pPacket[0], nSize);
}
