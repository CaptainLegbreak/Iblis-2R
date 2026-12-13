struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Client_14081D9B0
{
    char unk0x000[0x728];
    CRITICAL_SECTION tLock;                 // 0x728
};

struct Network_1407C0350
{
    char unk0x00[0x10];
    Client_14081D9B0* pClient;              // 0x10
};
extern Network_1407C0350* g_0000000141DEA290;   // 0x0000000141DEA290

class Object_14081D9B0
{
public:
    virtual ~Object_14081D9B0();

    volatile long nUsers;                   // 0x08, atomic
};

// Deletes the object, under the network client's lock when there is a client, and then only when nothing still uses it.
// 0x000000014081D9B0
void sub_000000014081D9B0(Object_14081D9B0* pObject)
{
    if (g_0000000141DEA290 && g_0000000141DEA290->pClient)
    {
        CRITICAL_SECTION* pLock = &g_0000000141DEA290->pClient->tLock;
        EnterCriticalSection(pLock);
        if (pObject->nUsers == 0)
            delete pObject;
        LeaveCriticalSection(pLock);
        return;
    }
    delete pObject;
}
