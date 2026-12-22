struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

// A string with an inline buffer; a negative capacity (top bit set) means the text is in that buffer.
struct String_14008E490
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;

    void Free()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct String_140035890;
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount_p);   // 0x0000000140069E00

template <unsigned long long N>
struct InlineString_14008E490 : String_14008E490
{
    char aBuffer[N];
};
struct Pair_140C7C590
{
    InlineString_14008E490<17> tFirst;      // 0x00
    InlineString_14008E490<64> tSecond;     // 0x30
};
void sub_0000000140C7C590(Pair_140C7C590* pThis);   // 0x0000000140C7C590
struct Reply_14008E490
{
    int nResult;                            // 0x00
    InlineString_14008E490<16> tMessage;    // 0x08
    Pair_140C7C590 tStatus;                 // 0x30
};
struct Client_14008E490;
void sub_0000000140C7DED0(Client_14008E490* pClient, Reply_14008E490* pReply);   // 0x0000000140C7DED0
struct Connection_14008E490 { char unk0x00[0x508230]; Client_14008E490* pClient; };
struct Manager_14008E490 { char unk0x00[0x508590]; Connection_14008E490* pConnection; };

// Feeds the client a successful login reply with status "200".
// 0x000000014008E490
void sub_000000014008E490()
{
    Connection_14008E490* pConnection = reinterpret_cast<Manager_14008E490*>(sub_0000000140C062C0())->pConnection;
    if (!pConnection)
        return;
    Client_14008E490* pClient = pConnection->pClient;
    if (!pClient)
        return;
    Reply_14008E490 tReply;
    tReply.nResult = 0;
    tReply.tMessage.pData = tReply.tMessage.aBuffer;
    tReply.tMessage.nSize = 0;
    tReply.tMessage.nCapacity = (long long)0x800000000000000Full;
    tReply.tMessage.aBuffer[0] = 0;
    sub_0000000140C7C590(&tReply.tStatus);
    tReply.nResult = 0;
    sub_0000000140069E00((String_140035890*)&tReply.tStatus.tFirst, "200", Param2_140069E00{ 3 });
    sub_0000000140C7DED0(pClient, &tReply);
    tReply.tStatus.tSecond.Free();
    tReply.tStatus.tFirst.Free();
    tReply.tMessage.Free();
}
