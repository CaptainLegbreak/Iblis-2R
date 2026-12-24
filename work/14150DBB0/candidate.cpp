struct IAllocator_14150DBB0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_14150DBB0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14150DBB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    __forceinline void Init()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 15;
        bLocal = 1;
        pData[0] = 0;
    }

    __forceinline ~String_14150DBB0()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }

    __forceinline void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

struct Uuid_14150DBB0
{
    unsigned int aWords[4];                 // 0x00
};

struct Service_14150DBB0
{
    virtual void Slot0();                   // 0x00
    virtual void Slot1();                   // 0x08
    virtual void Slot2();                   // 0x10
    virtual void Slot3();                   // 0x18
    virtual bool WriteValue(String_14150DBB0* pName, String_14150DBB0* pValue);  // 0x20
    virtual bool ReadValue(String_14150DBB0* pName, String_14150DBB0* pValue);   // 0x28
};

void sub_000000014005CDA0(String_14150DBB0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void sub_0000000140088E90(String_14150DBB0* pThis, String_14150DBB0* pOther);   // 0x0000000140088E90
unsigned int sub_0000000141507120();   // 0x0000000141507120
String_14150DBB0* sub_00000001415071E0(String_14150DBB0* pResult, const Uuid_14150DBB0* pUuid);   // 0x00000001415071E0
extern unsigned long long g_000000014198B178;   // 0x000000014198B178

struct Wrapper_14150DBB0
{
    String_14150DBB0* GetInstallationId(String_14150DBB0* pResult, Service_14150DBB0* pService);
};

// 0x000000014150DBB0
String_14150DBB0* Wrapper_14150DBB0::GetInstallationId(String_14150DBB0* pResult, Service_14150DBB0* pService)
{
    pResult->Init();
    bool bGenerated;
    if (pService)
    {
        String_14150DBB0 key;
        sub_000000014005CDA0(&key, "InstallationId", 14);
        bGenerated = !pService->ReadValue(&key, pResult);
    }
    else
        bGenerated = false;
    if (!bGenerated)
        return pResult;

    Uuid_14150DBB0 uuid;
    uuid.aWords[3] = sub_0000000141507120();
    uuid.aWords[2] = sub_0000000141507120();
    uuid.aWords[1] = sub_0000000141507120();
    uuid.aWords[0] = sub_0000000141507120();
    {
        String_14150DBB0 formatted;
        sub_00000001415071E0(&formatted, &uuid);
        sub_0000000140088E90(pResult, &formatted);
    }
    bool bFailed;
    {
        String_14150DBB0 key;
        sub_000000014005CDA0(&key, "InstallationId", 14);
        bFailed = !pService->WriteValue(&key, pResult);
    }
    if (bFailed)
        pResult->Clear();
    return pResult;
}
