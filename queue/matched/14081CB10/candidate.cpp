struct Connection_14081F400;
struct Packet_14081F400;
void sub_000000014081F400(Connection_14081F400* pThis, Packet_14081F400* pPacket, void* pContext);   // 0x000000014081F400

// 0x000000014081CB10
void sub_000000014081CB10(char* p1, void* p2)
{
    sub_000000014081F400((Connection_14081F400*)(*(void**)(p1 + 0x8)), (Packet_14081F400*)p2, 0);
}
