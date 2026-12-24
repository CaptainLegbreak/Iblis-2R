#include <string.h>
struct IMemory_1404AFF40
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1404AFF40* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Name_1404AFF40
{
    char szName[0x40];                      // 0x00
};

struct Text_1404AFF40
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;
    char aRoom[0x40];                       // 0x18

    __forceinline Text_1404AFF40() { pData = aRoom; nSize = 0; *pData = 0; *reinterpret_cast<unsigned long long*>(&pData + 2) = 0x800000000000003F; }
    __forceinline ~Text_1404AFF40()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
void sub_00000001404ABB60(const char* szName, Text_1404AFF40* pText);   // 0x00000001404ABB60
// iblis: differs the same function, seen through the types this unit names

struct Names_1404AFF40
{
    Name_1404AFF40* pData;                  // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline Name_1404AFF40* begin() { return pData; }
    __forceinline Name_1404AFF40* end() { return pData + nSize; }
};

static __forceinline void Copy(char* pTo, const char* pFrom)
{
    unsigned long long n = strlen(pFrom);
    n = n < 0x3F ? n : 0x3F;
    memcpy(pTo, pFrom, n);
    pTo[n] = 0;
}

// Replaces every name in the list with its text in the current language, cut to 63 characters.
// 0x00000001404AFF40
void sub_00000001404AFF40(Names_1404AFF40* pNames)
{
    for (Name_1404AFF40& t : *pNames)
    {
        Text_1404AFF40 tText;
        sub_00000001404ABB60(t.szName, &tText);
        Copy(t.szName, tText.pData);
    }
}
