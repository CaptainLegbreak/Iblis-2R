// From Iblis-Codex's client lookup by id (Source/D2Game/GAME/Clients.cpp): walk the id hash bucket.

struct D2ClientStrc
{
    int dwClientId;                                  // +0x00
    char _unk0x04[0x62C];
    D2ClientStrc* pServerNext;                       // +0x630
};

extern D2ClientStrc* gpClientList[256];   // 0x0000000142AAECA0

// 0x0000000140485320
D2ClientStrc* sub_0000000140485320(int nClientId)
{
    for (D2ClientStrc* pClient = gpClientList[(unsigned char)nClientId]; pClient; pClient = pClient->pServerNext)
    {
        if (pClient->dwClientId == nClientId)
        {
            return pClient;
        }
    }

    return nullptr;
}
