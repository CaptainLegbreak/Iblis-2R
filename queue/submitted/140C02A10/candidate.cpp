// Asks the network state manager to read the selected character: logs when none is selected, warns when a request is
// still pending (it is replaced), records the character as pending and, when asked to send, queues the request.
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Character_140C02A10
{
    char unk0x00[0x8];
    long long nId;                          // 0x08
};
struct Requests_140C02A10;
struct Insert_140C02A10
{
    void* pNode;
    void* pBucket;
    unsigned long long nHash;
    bool bInserted;
};
Insert_140C02A10* sub_0000000140B1B630(Requests_140C02A10* pRequests, Insert_140C02A10* pResult, const long long* pId);   // 0x0000000140B1B630

struct Manager_140C02A10
{
    char unk0x000000[0x550058];
    long long nPendingCharacter;            // 0x550058
    char unk0x550060[0x550198 - 0x550060];
    char tRequests[0x8];                    // 0x550198
};
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
Character_140C02A10* sub_00000001404C9460();   // 0x00000001404C9460
// iblis: differs called here with no argument: the caller sets none

// 0x0000000140C02A10
void sub_0000000140C02A10(bool bSend)
{
    Manager_140C02A10* pManager = (Manager_140C02A10*)sub_0000000140C062C0();
    Character_140C02A10* pCharacter = sub_00000001404C9460();
    if (!pCharacter)
    {
        sub_0000000140BD1C10("Network State Manager", 4, "<>", 0,
                             "Should not happen but character is not selected cannot make the request to read the character");
        return;
    }
    long long nId = pCharacter->nId;
    long long nPending = pManager->nPendingCharacter;
    long long nKey = nId;
    if (nPending)
        sub_0000000140BD1C10("\"NetworkStateManager\"", 4, "<>", 0,
                             "Requesting to read a character before previous request has been processed. %d will be replaced with %d",
                             nPending, nId);
    pManager->nPendingCharacter = nId;
    if (bSend)
    {
        Insert_140C02A10 tResult;
        sub_0000000140B1B630((Requests_140C02A10*)pManager->tRequests, &tResult, &nKey);
    }
}
