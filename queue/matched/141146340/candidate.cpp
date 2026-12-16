int sub_0000000140B7E370(void* pCurl, int nOption, ...);   // 0x0000000140B7E370

struct CurlAuthConfig
{
    unsigned char pad00[0x58];
    const char* szUsername;
    unsigned long long nUsernameLen;
    unsigned char pad68[0x18];
    const char* szPassword;
    unsigned long long nPasswordLen;
    unsigned char pad90[0x34];
    int nAuthType;
};

// 0x0000000141146340
bool sub_0000000141146340(void* pCurl, const CurlAuthConfig* pConfig)
{
    if (pConfig->nUsernameLen != 0 || pConfig->nPasswordLen != 0)
    {
        if (pConfig->nUsernameLen != 0)
        {
            sub_0000000140B7E370(pCurl, 0x27BD, pConfig->szUsername);
        }

        if (pConfig->nPasswordLen != 0)
        {
            sub_0000000140B7E370(pCurl, 0x27BE, pConfig->szPassword);
        }

        long nAuth = 1;
        switch (pConfig->nAuthType)
        {
        case 0:
        case 1:
            nAuth = 1;
            break;
        case 2:
            nAuth = 2;
            break;
        default:
            nAuth = 1;
            break;
        }

        sub_0000000140B7E370(pCurl, 0x6B, nAuth);
    }

    return true;
}
