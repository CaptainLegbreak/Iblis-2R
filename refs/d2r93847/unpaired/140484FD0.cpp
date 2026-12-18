// CLIENTS_GetNext. Body from Iblis-Codex (Source/D2Game/GAME/Clients.cpp, 1.14d 0x00539080).
// pNext at +0x628: the client-by-id walk at 0x140484D90 follows the same member.
struct D2ClientStrc
{
    char _unk0x00[0x628];
    D2ClientStrc* pNext;   // +0x628
};

// 0x0000000140484FD0
D2ClientStrc* CLIENTS_GetNext(D2ClientStrc* pClient)
{
    return pClient->pNext;
}
