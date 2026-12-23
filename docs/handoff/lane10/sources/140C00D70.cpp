extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

// The registry the game's services are found in.
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
__declspec(noalias) void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Entry_140C00D70
{
    char aPad00[0x18];
    struct Message_141E0F938* pMessage;     // 0x18
};
struct Message_141E0F938;
extern Entry_140C00D70* g_0000000141E0F938;   // 0x0000000141E0F938

struct Client_140C00D70
{
    char aPad00[0xF0];
    char tAccount[0x50819C - 0xF0];         // 0xF0
    int nState;                             // 0x50819C
};

struct Services_140C00D70
{
    char aPad00[0x50B4A8];
    Client_140C00D70* pClient;              // 0x50B4A8
    char aPad50B4B0[0x50B4C8 - 0x50B4B0];
    Message_141E0F938* pSettings;           // 0x50B4C8
};

struct Info_140C00D70
{
    char* pName;                            // 0x00
    unsigned long long nLength;             // 0x08... placeholder
};
