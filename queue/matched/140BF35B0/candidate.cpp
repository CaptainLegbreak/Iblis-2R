void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Text_140BF35B0
{
    const char* pData;
    unsigned long long nSize;
};

// The friend-info message the service returns.
struct FriendInfoMessage_140BF35B0
{
    char pad00[0x38];
    unsigned long long nAccountId;          // 0x38
    Text_140BF35B0* pBattleTag;             // 0x40
    Text_140BF35B0* pName;                  // 0x48
    int n50;                                // 0x50
    int n54;                                // 0x54
    int n58;                                // 0x58
    bool b5C;                               // 0x5C
    bool b5D;                               // 0x5D
    bool b5E;                               // 0x5E
    char pad5F;
    Text_140BF35B0* pNote;                  // 0x60
    unsigned char nState;                   // 0x68
};

struct FriendInfo_140BF35B0
{
    char pad00[0x10];
    long long nError;                       // 0x10
    void* p18;                              // 0x18
    char pad20[0x30 - 0x20];
    unsigned long long nAccountId;          // 0x30
    char tBattleTag[0x28];                  // 0x38
    char tName[0x28];                       // 0x60
    int n88;                                // 0x88
    int n8C;                                // 0x8C
    bool b90;                               // 0x90
    char pad91[3];
    int n94;                                // 0x94
    bool b98;                               // 0x98
    unsigned char nState;                   // 0x99
    bool b9A;                               // 0x9A
    char pad9B[5];
    char tNote[0x28];                       // 0xA0
};

struct FriendInfoRequest_140BF35B0
{
    char pad00[0x18];
    int nState;                             // 0x18
    char pad1C[0x40 - 0x1C];
    FriendInfo_140BF35B0* pResult;          // 0x40

    void OnResult(long long nError, void* p, FriendInfoMessage_140BF35B0* pMessage);
};

inline unsigned char ConvertState_140BF35B0(unsigned char nState)
{
    switch (nState)
    {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    }
    return 0;
}

// 0x0000000140BF35B0
void FriendInfoRequest_140BF35B0::OnResult(long long nError, void* p, FriendInfoMessage_140BF35B0* pMessage)
{
    pResult->nError = nError;
    pResult->p18 = p;
    FriendInfo_140BF35B0* pInfo = pResult;
    if (pInfo && !nError)
    {
        pInfo->nAccountId = pMessage->nAccountId;
        ((String_1400357E0*)(pInfo->tBattleTag))->assign(pMessage->pBattleTag->pData, pMessage->pBattleTag->nSize);
        ((String_1400357E0*)(pInfo->tName))->assign(pMessage->pName->pData, pMessage->pName->nSize);
        pInfo->n88 = pMessage->n50;
        pInfo->n8C = pMessage->n54;
        pInfo->b90 = pMessage->b5C;
        pInfo->n94 = pMessage->n58;
        pInfo->b98 = pMessage->b5D;
        pInfo->nState = ConvertState_140BF35B0(pMessage->nState);
        pInfo->b9A = pMessage->b5E;
        ((String_1400357E0*)(pInfo->tNote))->assign(pMessage->pNote->pData, pMessage->pNote->nSize);
    }
    else
    {
        sub_0000000140B57020("FriendInfoRequest", 4, "<>", 0, "D2BackendServices: NetworkStateRequest: Friend Info: Could not reinterpret request result. Was TriggerInternal called?");
    }
    nState = 3;
}
