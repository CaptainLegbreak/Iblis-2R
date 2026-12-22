// 0x00000001407CCD80  looks a name up in the shared JSON table under its lock and returns its int value
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141E2A180;   // 0x0000000141E2A180
extern bool g_0000000141EF7037;   // 0x0000000141EF7037

struct Member_000000014006A120
{
    ~Member_000000014006A120();   // 0x000000014006A120
    char aData[0x38];
};

struct JsonValue{unsigned long long data,flags;};
struct JsonMember{JsonValue name,value;};
struct JsonObject{unsigned count,capacity;unsigned long long members;};
JsonMember** sub_0000000140069470(JsonObject*,JsonMember**,const void*); // 0x0000000140069470

struct Object_00000001407C68F0
{
    Object_00000001407C68F0();   // 0x0000000140069180
    ~Object_00000001407C68F0() { sub_0000000140069EC0(); }
    void sub_0000000140069EC0();   // 0x0000000140069EC0

    char aHead[0x20];                       // 0x00
    Member_000000014006A120 tMember;        // 0x20
};

__forceinline Object_00000001407C68F0* GetTable()
{
    static Object_00000001407C68F0 s_tObject;
    return &s_tObject;
}

struct Guard_1407CCD80
{
    _RTL_SRWLOCK* pLock;
    explicit Guard_1407CCD80(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Guard_1407CCD80() { ReleaseSRWLockExclusive(pLock); }
};

// 0x00000001407CCD80
bool sub_00000001407CCD80(const char* szName, int* pValue)
{
    if (!szName || !pValue || !g_0000000141EF7037)
        return false;
    Guard_1407CCD80 tGuard(&g_0000000141E2A180);
    JsonObject* pObject = (JsonObject*)GetTable();
    JsonMember* pFound;
    JsonMember* pAt = *sub_0000000140069470(pObject, &pFound, szName);
    JsonMember* pEnd = (JsonMember*)(pObject->members & 0xffffffffffffULL) + pObject->count;
    if (pAt != pEnd && ((pAt->value.flags >> 54) & 1))
    {
        *pValue = (int)pAt->value.data;
        return true;
    }
    return false;
}
