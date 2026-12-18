// SCMD_SendRawPacket. Body from Iblis-Codex (Source/D2Game/GAME/SCmd.cpp, 1.14d 0x0053E8D0).
struct D2ClientStrc;

void D2GAME_PACKETS_SendPacket(D2ClientStrc* pClient, const void* pPacket, int nPacketSize);   // 0x00000001404817F0

// 0x0000000140477310
void SCMD_SendRawPacket(D2ClientStrc* pClient, const void* pPacket, int nPacketSize)
{
    D2GAME_PACKETS_SendPacket(pClient, pPacket, nPacketSize);
}
