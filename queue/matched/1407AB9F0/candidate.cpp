struct Connection_1407AE2E0;
struct Packet_1407AE2E0;
void sub_00000001407AE2E0(Connection_1407AE2E0* pThis, Packet_1407AE2E0* pPacket, void* pContext);   // 0x00000001407AE2E0

// 0x00000001407AB9F0
void sub_00000001407AB9F0(char* p1, void* p2)
{
    sub_00000001407AE2E0((Connection_1407AE2E0*)(*(void**)(p1 + 0x8)), (Packet_1407AE2E0*)p2, 0);
}
