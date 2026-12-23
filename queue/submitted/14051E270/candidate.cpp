#include <string.h>
struct IMemory_14051E270
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14051E270* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Name_14051E270
{
    char szName[0x40];                      // 0x00
};

struct Text_14051E270
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;
    char aRoom[0x40];                       // 0x18

    __forceinline Text_14051E270() { pData = aRoom; nSize = 0; *pData = 0; *reinterpret_cast<unsigned long long*>(&pData + 2) = 0x800000000000003F; }
    __forceinline ~Text_14051E270()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
void sub_0000000140519EF0(const char* szName, Text_14051E270* pText);   // 0x0000000140519EF0
// iblis: differs the same function, seen through the types this unit names

struct Names_14051E270
{
    Name_14051E270* pData;                  // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline Name_14051E270* begin() { return pData; }
    __forceinline Name_14051E270* end() { return pData + nSize; }
};

static __forceinline void Copy(char* pTo, const char* pFrom)
{
    unsigned long long n = strlen(pFrom);
    n = n < 0x3F ? n : 0x3F;
    memcpy(pTo, pFrom, n);
    pTo[n] = 0;
}

// Replaces every name in the list with its text in the current language, cut to 63 characters.
// 0x000000014051E270
void sub_000000014051E270(Names_14051E270* pNames)
{
    for (Name_14051E270& t : *pNames)
    {
        Text_14051E270 tText;
        sub_0000000140519EF0(t.szName, &tText);
        Copy(t.szName, tText.pData);
    }
}
