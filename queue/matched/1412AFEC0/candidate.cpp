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
struct String_1400357E0
{
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct String_14007A040;
// Sends one request with the given method name, body and owner.
void sub_00000001412B05A0(void* pClient, void* pUrl, String_14007A040* pMethod, void* pBody, void* pHeaders, void* pCallback, void* pOwner);   // 0x00000001412B05A0

// Sends a DELETE request with an empty body and no owner.
// 0x00000001412AFEC0
void sub_00000001412AFEC0(void* pClient, void* pUrl, void* pHeaders, void* pCallback)
{
    String_1400357E0 tBody("", 0);
    String_1400357E0 tMethod("DELETE", 6);
    sub_00000001412B05A0(pClient, pUrl, (String_14007A040*)&tMethod, &tBody, pHeaders, pCallback, nullptr);
}
