void sub_0000000140BD1C10(const char*,int,const char*,int,const char*,...); // 0x0000000140BD1C10

struct Stream_140C123F0
{
    int nKind;                      // 0x00
};

// A tracked stream entry (0x30 bytes).
struct Entry_140C123F0
{
    char aData[0x30];
};

Entry_140C123F0* sub_0000000140C19A80(Entry_140C123F0* pFirst, Entry_140C123F0* pLast, Stream_140C123F0* pStream);   // 0x0000000140C19A80

struct Channels_140C123F0;
void sub_0000000140C67130(Channels_140C123F0* pChannels, Stream_140C123F0* pStream, bool bNotify);   // 0x0000000140C67130

struct ClientChatService_140C123F0
{
    char unk0x00[0x18];
    Entry_140C123F0* pStreams;      // 0x18
    unsigned long long nStreams;    // 0x20
    char unk0x28[0x70D0 - 0x28];
    char tChannels[1];              // 0x70D0

    void CloseStream(Stream_140C123F0* pStream);
};

void sub_0000000140C15DC0(ClientChatService_140C123F0* pThis, Stream_140C123F0* pStream, bool bNotify);   // 0x0000000140C15DC0

// Closes a tracked stream according to its kind.
// 0x0000000140C123F0
void ClientChatService_140C123F0::CloseStream(Stream_140C123F0* pStream)
{
    Entry_140C123F0* pEnd = pStreams + nStreams;
    if (sub_0000000140C19A80(pStreams, pEnd, pStream) == pEnd)
        return;
    switch (pStream->nKind)
    {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        sub_0000000140C67130(reinterpret_cast<Channels_140C123F0*>(tChannels), pStream, true);
        break;
    case 7:
        sub_0000000140C67130(reinterpret_cast<Channels_140C123F0*>(tChannels), pStream, true);
        // fall through
    case 6:
        sub_0000000140C15DC0(this, pStream, true);
        break;
    default:
        sub_0000000140BD1C10("ClientChatService", 4, "<>", 0, "Cannot close stream of kind %d", pStream->nKind);
        break;
    }
}
