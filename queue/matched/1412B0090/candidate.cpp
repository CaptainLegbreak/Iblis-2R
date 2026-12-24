// Sends a PUT request with a plain body.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// Sends one request with the given method name, body and owner.
void sub_00000001412B05A0(void* pClient, void* pUrl, String_14007A040* pMethod, void* pBody, void* pHeaders, void* pCallback, void* pOwner);   // 0x00000001412B05A0

inline void Destroy_1412B0090(String_14007A040& tString)
{
    if (!tString.bLocal)
    {
        char* pData = tString.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}

// 0x00000001412B0090
void sub_00000001412B0090(void* pClient, void* pUrl, void* pBody, void* pHeaders, void* pCallback)
{
    String_14007A040 tMethod;
    sub_000000014005CDB0((String_1400357E0*)&tMethod, "PUT", 3);
    sub_00000001412B05A0(pClient, pUrl, &tMethod, pBody, pHeaders, pCallback, nullptr);
    Destroy_1412B0090(tMethod);
}
