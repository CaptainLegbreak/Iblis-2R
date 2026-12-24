extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct CriticalSection_141082060
{
    char aData[0x28];
};

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416DE220[];   // 0x00000001416DE220

struct Message_1410F2100
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    float n18;                                // 0x18
    float n1C;                                // 0x1C
    float n20;                                // 0x20

    Message_1410F2100()
    {
        pMetadata = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pVtbl = g_00000001416DE220;
    }

    ~Message_1410F2100()
    {
        pVtbl = g_00000001416DE220;
        sub_0000000140A02FE0(&pMetadata);
    }

    void Clear()
    {
        ((void (*)(Message_1410F2100*))pVtbl[3])(this);
    }

    void MergeFrom(const Message_1410F2100* pFrom);   // 0x00000001410F2100

    Message_1410F2100& operator=(const Message_1410F2100& from)
    {
        if (&from != this)
        {
            Clear();
            MergeFrom(&from);
        }
        return *this;
    }
};

struct Owner_141082060
{
    char _unk0x00[0x40];
    Message_1410F2100 message;              // 0x40
    CriticalSection_141082060 lock;         // 0x68

    void ResetMessage();
};

// Under the lock, resets the message to a default-constructed one.
// 0x0000000141082060
void Owner_141082060::ResetMessage()
{
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)&lock);
    message = Message_1410F2100();
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)&lock);
}
