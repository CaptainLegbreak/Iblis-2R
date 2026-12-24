extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

// The registry the game's services are found in.
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

extern void* g_00000001416DE220[];   // 0x00000001416DE220
__declspec(noalias) void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Entry_140B86180
{
    char aPad00[0x18];
    struct Message_141D20718* pMessage;     // 0x18
};
struct Message_141D20718;
extern Entry_140B86180* g_0000000141D20718;   // 0x0000000141D20718

struct Client_140B86180
{
    char aPad00[0xF0];
    char tAccount[0x50819C - 0xF0];         // 0xF0
    int nState;                             // 0x50819C
};

struct Services_140B86180
{
    char aPad00[0x50B4A8];
    Client_140B86180* pClient;              // 0x50B4A8
    char aPad50B4B0[0x50B4C8 - 0x50B4B0];
    Message_141D20718* pSettings;           // 0x50B4C8
};

struct Info_140B86180
{
    char* pName;                            // 0x00
    unsigned long long nLength;             // 0x08... placeholder
};
