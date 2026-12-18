// D2R-only (ClientChatService.cpp): forwards to the notification service when the client is connected.
// Written from the disassembly.

struct Unk_14138CBA0_Notifications
{
    void sub_00000001413E8240(const unsigned long long& nValue);   // 0x00000001413E8240
};

struct ClientChatService
{
    char _unk0x0000[0x70C8];
    void* pConnection;                                       // +0x70C8
    char _unk0x70D0[0x2138];
    Unk_14138CBA0_Notifications tNotifications;              // +0x9208
};

// 0x000000014138CBA0
void sub_000000014138CBA0(ClientChatService* pService, unsigned long long nValue)
{
    if (pService->pConnection)
    {
        pService->tNotifications.sub_00000001413E8240(nValue);
    }
}
