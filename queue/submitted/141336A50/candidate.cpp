struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// Sends one request with the given method name, body and owner.
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
void sub_0000000141337050(void* pClient, void* pUrl, String_140088E90* pMethod, void* pBody, void* pHeaders, void* pCallback, void* pOwner);   // 0x0000000141337050

inline void Destroy_141336A50(String_140088E90& tString)
{
    if (!tString.bLocal)
    {
        char* pData = tString.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

// Sends a GET request with an empty body, passing the owner too.
// 0x0000000141336A50
void sub_0000000141336A50(void* pClient, void* pUrl, void* pOwner, void* pHeaders, void* pCallback)
{
    String_140088E90 tBody;
    sub_000000014005CDA0((String_140035890*)&tBody, g_00000001415F6C40, 0);
    String_140088E90 tMethod;
    sub_000000014005CDA0((String_140035890*)&tMethod, "DELETE", 6);
    sub_0000000141337050(pClient, pUrl, &tMethod, &tBody, pHeaders, pCallback, pOwner);
    Destroy_141336A50(tMethod);
    Destroy_141336A50(tBody);
}
