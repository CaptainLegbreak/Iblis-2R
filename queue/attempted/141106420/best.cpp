extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct CriticalSection_141106420
{
    char aData[0x28];
};

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

struct Message_1411765B0
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    float n18;                                // 0x18
    float n1C;                                // 0x1C
    float n20;                                // 0x20

    Message_1411765B0()
    {
        pMetadata = nullptr;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pVtbl = g_00000001417CBF80;
    }

    ~Message_1411765B0()
    {
        pVtbl = g_00000001417CBF80;
        sub_0000000140A7CCF0(&pMetadata);
    }

    void Clear()
    {
        ((void (*)(Message_1411765B0*))pVtbl[3])(this);
    }

    void MergeFrom(const Message_1411765B0* pFrom);   // 0x00000001411765B0

    Message_1411765B0& operator=(const Message_1411765B0& from)
    {
        if (&from != this)
        {
            Clear();
            MergeFrom(&from);
        }
        return *this;
    }
};

struct Owner_141106420
{
    char _unk0x00[0x40];
    Message_1411765B0 message;              // 0x40
    CriticalSection_141106420 lock;         // 0x68

    void ResetMessage();
};

// Under the lock, resets the message to a default-constructed one.
// 0x0000000141106420
void Owner_141106420::ResetMessage()
{
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)&lock);
    message = Message_1411765B0();
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)&lock);
}
