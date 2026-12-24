// Asks the network state manager to read the selected character: logs when none is selected, warns when a request is
// still pending (it is replaced), records the character as pending and, when asked to send, queues the request.
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Character_140B87E20
{
    char unk0x00[0x8];
    long long nId;                          // 0x08
};
struct Requests_140B87E20;
struct Insert_140B87E20
{
    void* pNode;
    void* pBucket;
    unsigned long long nHash;
    bool bInserted;
};
Insert_140B87E20* Insert(Requests_140B87E20* pRequests, Insert_140B87E20* pResult, const long long* pId);   // 0x0000000140AA1760

struct Manager_140B87E20
{
    char unk0x000000[0x550058];
    long long nPendingCharacter;            // 0x550058
    char unk0x550060[0x550198 - 0x550060];
    char tRequests[0x8];                    // 0x550198
};
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
Character_140B87E20* sub_000000014047D030();   // 0x000000014047D030
// iblis: differs called here with no argument: the caller sets none

// 0x0000000140B87E20
void sub_0000000140B87E20(bool bSend)
{
    Manager_140B87E20* pManager = (Manager_140B87E20*)sub_0000000140B8B7B0();
    Character_140B87E20* pCharacter = sub_000000014047D030();
    if (!pCharacter)
    {
        sub_0000000140B57020("Network State Manager", 4, "<>", 0,
                             "Should not happen but character is not selected cannot make the request to read the character");
        return;
    }
    long long nId = pCharacter->nId;
    long long nPending = pManager->nPendingCharacter;
    long long nKey = nId;
    if (nPending)
        sub_0000000140B57020("\"NetworkStateManager\"", 4, "<>", 0,
                             "Requesting to read a character before previous request has been processed. %d will be replaced with %d",
                             nPending, nId);
    pManager->nPendingCharacter = nId;
    if (bSend)
    {
        Insert_140B87E20 tResult;
        Insert((Requests_140B87E20*)pManager->tRequests, &tResult, &nKey);
    }
}
