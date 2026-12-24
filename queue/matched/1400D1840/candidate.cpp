#include <cstring>
struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    explicit String_1400357E0(const char* szText)
    {
        sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0);
    }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0(); // 0x0000000140B8B7B0
struct Registry_140BC88B0;
int sub_0000000140BC88B0(Registry_140BC88B0* pRegistry, String_1400357E0* pName); // 0x140BC88B0

struct Object_1400D1840
{
    char unk0x00[0xFF];
    char szName[1];                 // 0xFF
};

// 0x1400D1840
int sub_00000001400D1840(Object_1400D1840* pObject)
{
    if (pObject) {
        int nResult;
        {
            String_1400357E0 tName(pObject->szName);
            Registry_140BC88B0* pRegistry = reinterpret_cast<Registry_140BC88B0*>(reinterpret_cast<char*>(sub_0000000140B8B7B0()) + 0x5089A8);
            nResult = sub_0000000140BC88B0(pRegistry, &tName);
        }
        return nResult == 2;
    }
    return 0;
}
