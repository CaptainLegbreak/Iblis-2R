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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    explicit String_140035890(const char* szText)
    {
        sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0);
    }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0(); // 0x0000000140C062C0
struct Registry_140C43CE0;
int sub_0000000140C43CE0(Registry_140C43CE0* pRegistry, String_140035890* pName); // 0x140C43CE0

struct Object_1400E8D40
{
    char unk0x00[0xFF];
    char szName[1];                 // 0xFF
};

// 0x1400E8D40
int sub_00000001400E8D40(Object_1400E8D40* pObject)
{
    if (pObject) {
        int nResult;
        {
            String_140035890 tName(pObject->szName);
            Registry_140C43CE0* pRegistry = reinterpret_cast<Registry_140C43CE0*>(reinterpret_cast<char*>(sub_0000000140C062C0()) + 0x5089D8);
            nResult = sub_0000000140C43CE0(pRegistry, &tName);
        }
        return nResult == 2;
    }
    return 0;
}
