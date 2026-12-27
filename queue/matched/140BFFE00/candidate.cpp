struct Session_140BFFE00
{
    char unk0x00[8];
    int nState;                     // 0x08
    char unk0x0C[0x0C];
    int nResult;                    // 0x18
    char unk0x1C[4];
    void* pError;                   // 0x20
};

void sub_0000000140BFFE60(Session_140BFFE00* pSession, void* pError, void* pText);   // 0x0000000140BFFE60
// iblis: differs the callers each see their own part of the session

// Finishes a session: without an error it is marked as done, otherwise the error is reported.
// 0x0000000140BFFE00
void sub_0000000140BFFE00(Session_140BFFE00* pSession, void* pError, void* pText)
{
    if (!pError)
    {
        pSession->nResult = 3;
        pSession->pError = pError;
    }
    else
    {
        sub_0000000140BFFE60(pSession, pError, pText);
    }
    pSession->nState = 2;
}
