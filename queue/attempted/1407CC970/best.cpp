struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

// RapidJSON (MIT) value layout, as in 0x1402C2B20
struct JsonValue
{
    union
    {
        int i;
        unsigned int u;
        __int64 i64;
        unsigned __int64 u64;
        double d;
    } n;                        // +0x00
    char pad08[6];
    unsigned short flags;       // +0x0E

    const char* GetString() const
    {
        return (flags & 0x1000) ? (const char*)this : (const char*)(*(const unsigned long long*)((const char*)this + 8) & 0xFFFFFFFFFFFFull);
    }
};

struct JsonMember
{
    JsonValue name;             // +0x00
    JsonValue value;            // +0x10
};

struct JsonObject
{
    unsigned int nSize;                 // +0x00
    unsigned int nCapacity;             // +0x04
    unsigned long long nMembers;        // +0x08: member array in the low 48 bits, flags above
};

JsonMember** sub_0000000140069470(JsonObject* pObject, JsonMember** ppOut, const void* pName);   // 0x0000000140069470
void sub_0000000140069EC0(void* pObject);   // 0x0000000140069EC0
void sub_000000014006A120(void* pObject);   // 0x000000014006A120
int sub_00000001400649E0(char* szBuffer, unsigned long long nBufferSize, const char* szFormat, ...);   // 0x00000001400649E0

// The settings document: its root object, then the pools its constructor sets up.
struct Pool_140069180
{
    JsonObject tRoot;                   // 0x00
    char aUnk10[0x10];                  // 0x10
    char aStack[0x40];                  // 0x20

    Pool_140069180();   // 0x0000000140069180
    // iblis: differs the document's constructor (other units call it as a function returning the object)
    ~Pool_140069180()
    {
        sub_0000000140069EC0(this);
        sub_000000014006A120(aStack);
    }
};

struct Lock_1407CC970
{
    _RTL_SRWLOCK* pLock;
    Lock_1407CC970(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Lock_1407CC970() { ReleaseSRWLockExclusive(pLock); }
};

extern bool g_0000000141EF7037;   // 0x0000000141EF7037
extern _RTL_SRWLOCK g_0000000141E2A180;   // 0x0000000141E2A180

// Copies the global setting's text into the buffer; false when there is no such setting or nothing was written.
// 0x00000001407CC970
bool sub_00000001407CC970(const char* szName, char* szBuffer, unsigned int nBufferSize)
{
    if (!szName || !szBuffer || !g_0000000141EF7037)
        return false;
    Lock_1407CC970 tLock(&g_0000000141E2A180);
    static Pool_140069180 s_tSettings;
    JsonMember* pFound;
    sub_0000000140069470(&s_tSettings.tRoot, &pFound, szName);
    JsonMember* pEnd = (JsonMember*)(s_tSettings.tRoot.nMembers & 0xFFFFFFFFFFFFull) + s_tSettings.tRoot.nSize;
    if (pEnd != pFound)
        return sub_00000001400649E0(szBuffer, nBufferSize, "%s", pFound->value.GetString()) != 0;
    return false;
}
