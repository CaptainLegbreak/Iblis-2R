typedef unsigned long long size_t;
extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nSize);
extern "C" __declspec(dllimport) unsigned short __stdcall htons(unsigned short nHostShort);

unsigned int sub_000000014150D910();   // 0x000000014150D910

#pragma pack(push, 1)
// NetBIOS session header followed by the SMB1 header.
struct SmbHeader_140BA4200
{
    unsigned char nType;                    // 0x00
    unsigned char nSessionFlags;            // 0x01
    unsigned short nLength;                 // 0x02
    unsigned int nProtocol;                 // 0x04
    unsigned char nCommand;                 // 0x08
    unsigned int nStatus;                   // 0x09
    unsigned char nFlags;                   // 0x0D
    unsigned short nFlags2;                 // 0x0E
    unsigned short nPidHigh;                // 0x10
    unsigned char aSignature[8];            // 0x12
    unsigned short nReserved;               // 0x1A
    unsigned short nTid;                    // 0x1C
    unsigned short nPid;                    // 0x1E
    unsigned short nUid;                    // 0x20
    unsigned short nMid;                    // 0x22
};
#pragma pack(pop)

struct Session_140BA4200
{
    char pad000[0x6FC];
    unsigned short nUid;                    // 0x6FC
};

struct Tree_140BA4200
{
    char pad00[0x10];
    unsigned short nTid;                    // 0x10
};

struct Connection_140BA4200
{
    char pad000[0x18];
    Session_140BA4200* pSession;            // 0x18
    char pad020[0x1B8 - 0x20];
    Tree_140BA4200* pTree;                  // 0x1B8
};

// Fills in the header of an SMB request with the given command and payload length.
// 0x0000000140BA4200
void sub_0000000140BA4200(Connection_140BA4200* pConnection, SmbHeader_140BA4200* pHeader, unsigned char nCommand, int nLength)
{
    Session_140BA4200* pSession = pConnection->pSession;
    Tree_140BA4200* pTree = pConnection->pTree;
    memset(pHeader, 0, sizeof(SmbHeader_140BA4200));
    pHeader->nLength = htons((unsigned short)(nLength + 0x20));
    pHeader->nFlags2 = 0x41;
    pHeader->nProtocol = 0x424D53FF;
    pHeader->nCommand = nCommand;
    pHeader->nFlags = 0x18;
    pHeader->nUid = pSession->nUid;
    pHeader->nTid = pTree->nTid;
    unsigned int nPid = sub_000000014150D910();
    pHeader->nPidHigh = (unsigned short)(nPid >> 16);
    pHeader->nPid = (unsigned short)nPid;
}
