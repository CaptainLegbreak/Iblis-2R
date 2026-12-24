void sub_0000000140B57020(const char*,int,const char*,int,const char*,...); // 0x0000000140B57020

struct Stream_140B97730
{
    int nKind;                      // 0x00
};

// A tracked stream entry (0x30 bytes).
struct Entry_140B97730
{
    char aData[0x30];
};

Entry_140B97730* sub_0000000140B9EDB0(Entry_140B97730* pFirst, Entry_140B97730* pLast, Stream_140B97730* pStream);   // 0x0000000140B9EDB0

struct Channels_140B97730;
void sub_0000000140BEBD20(Channels_140B97730* pChannels, Stream_140B97730* pStream, bool bNotify);   // 0x0000000140BEBD20

struct ClientChatService_140B97730
{
    char unk0x00[0x18];
    Entry_140B97730* pStreams;      // 0x18
    unsigned long long nStreams;    // 0x20
    char unk0x28[0x70D0 - 0x28];
    char tChannels[1];              // 0x70D0

    void CloseStream(Stream_140B97730* pStream);
};

void sub_0000000140B9B100(ClientChatService_140B97730* pThis, Stream_140B97730* pStream, bool bNotify);   // 0x0000000140B9B100

// Closes a tracked stream according to its kind.
// 0x0000000140B97730
void ClientChatService_140B97730::CloseStream(Stream_140B97730* pStream)
{
    Entry_140B97730* pEnd = pStreams + nStreams;
    if (sub_0000000140B9EDB0(pStreams, pEnd, pStream) == pEnd)
        return;
    switch (pStream->nKind)
    {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        sub_0000000140BEBD20(reinterpret_cast<Channels_140B97730*>(tChannels), pStream, true);
        break;
    case 7:
        sub_0000000140BEBD20(reinterpret_cast<Channels_140B97730*>(tChannels), pStream, true);
        // fall through
    case 6:
        sub_0000000140B9B100(this, pStream, true);
        break;
    default:
        sub_0000000140B57020("ClientChatService", 4, "<>", 0, "Cannot close stream of kind %d", pStream->nKind);
        break;
    }
}
