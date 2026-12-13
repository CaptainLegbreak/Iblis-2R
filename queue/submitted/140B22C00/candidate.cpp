int __stdcall SFileAuthenticateArchive(void* hArchive, int* pResult);   // 0x0000000140B1F290
struct D2Archive140B22C00Strc
{
    char pUnused00[0x88];
    void* hArchive;
};

// Maps the archive's authentication result to the game's verification level.
// 0x0000000140B22C00
int sub_0000000140B22C00(D2Archive140B22C00Strc* pArchive)
{
    int nResult = 0;
    SFileAuthenticateArchive(pArchive->hArchive, &nResult);
    int nLevel;
    switch ((unsigned int)nResult)
    {
    case 0:
        nLevel = 1;
        break;
    case 1:
    case 2:
        nLevel = 2;
        break;
    case 3:
        nLevel = 4;
        break;
    case 5:
        nLevel = 0;
        break;
    default:
        nLevel = 1;
        break;
    }
    return nLevel;
}
