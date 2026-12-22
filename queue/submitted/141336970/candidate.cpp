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
struct String_140035890
{
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct String_140088E90;
// Sends one request with the given method name, body and owner.
void sub_0000000141337050(void* pClient, void* pUrl, String_140088E90* pMethod, void* pBody, void* pHeaders, void* pCallback, void* pOwner);   // 0x0000000141337050

// Sends a DELETE request with an empty body and no owner.
// 0x0000000141336970
void sub_0000000141336970(void* pClient, void* pUrl, void* pHeaders, void* pCallback)
{
    String_140035890 tBody(g_00000001415F6C40, 0);
    String_140035890 tMethod("DELETE", 6);
    sub_0000000141337050(pClient, pUrl, (String_140088E90*)&tMethod, &tBody, pHeaders, pCallback, nullptr);
}
