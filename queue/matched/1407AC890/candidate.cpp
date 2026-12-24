struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Client_1407AC890
{
    char unk0x000[0x728];
    CRITICAL_SECTION tLock;                 // 0x728
};

struct Network_14074FB60
{
    char unk0x00[0x10];
    Client_1407AC890* pClient;              // 0x10
};
extern Network_14074FB60* g_0000000141CFB088;   // 0x0000000141CFB088

class Object_1407AC890
{
public:
    virtual ~Object_1407AC890();

    volatile long nUsers;                   // 0x08, atomic
};

// Deletes the object, under the network client's lock when there is a client, and then only when nothing still uses it.
// 0x00000001407AC890
void sub_00000001407AC890(Object_1407AC890* pObject)
{
    if (g_0000000141CFB088 && g_0000000141CFB088->pClient)
    {
        CRITICAL_SECTION* pLock = &g_0000000141CFB088->pClient->tLock;
        EnterCriticalSection(pLock);
        if (pObject->nUsers == 0)
            delete pObject;
        LeaveCriticalSection(pLock);
        return;
    }
    delete pObject;
}
