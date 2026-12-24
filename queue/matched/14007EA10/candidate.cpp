struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

// A string with an inline buffer; a negative capacity (top bit set) means the text is in that buffer.
struct String_14007EA10
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;

    void Free()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct String_1400357E0;
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount_p);   // 0x00000001400648B0

template <unsigned long long N>
struct InlineString_14007EA10 : String_14007EA10
{
    char aBuffer[N];
};
struct Pair_140C00C70
{
    InlineString_14007EA10<17> tFirst;      // 0x00
    InlineString_14007EA10<64> tSecond;     // 0x30
};
void sub_0000000140C00C70(Pair_140C00C70* pThis);   // 0x0000000140C00C70
struct Reply_14007EA10
{
    int nResult;                            // 0x00
    InlineString_14007EA10<16> tMessage;    // 0x08
    Pair_140C00C70 tStatus;                 // 0x30
};
struct Client_14007EA10;
void sub_0000000140C025A0(Client_14007EA10* pClient, Reply_14007EA10* pReply);   // 0x0000000140C025A0
struct Connection_14007EA10 { char unk0x00[0x508230]; Client_14007EA10* pClient; };
struct Manager_14007EA10 { char unk0x00[0x508590]; Connection_14007EA10* pConnection; };

// Feeds the client a successful login reply with status "200".
// 0x000000014007EA10
void sub_000000014007EA10()
{
    Connection_14007EA10* pConnection = reinterpret_cast<Manager_14007EA10*>(sub_0000000140B8B7B0())->pConnection;
    if (!pConnection)
        return;
    Client_14007EA10* pClient = pConnection->pClient;
    if (!pClient)
        return;
    Reply_14007EA10 tReply;
    tReply.nResult = 0;
    tReply.tMessage.pData = tReply.tMessage.aBuffer;
    tReply.tMessage.nSize = 0;
    tReply.tMessage.nCapacity = (long long)0x800000000000000Full;
    tReply.tMessage.aBuffer[0] = 0;
    sub_0000000140C00C70(&tReply.tStatus);
    tReply.nResult = 0;
    sub_00000001400648B0((String_1400357E0*)&tReply.tStatus.tFirst, "200", Param2_1400648B0{ 3 });
    sub_0000000140C025A0(pClient, &tReply);
    tReply.tStatus.tSecond.Free();
    tReply.tStatus.tFirst.Free();
    tReply.tMessage.Free();
}
