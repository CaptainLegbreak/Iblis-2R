#include "D2R/BlzString.h"
extern "C" int __cdecl strcmp(const char* a, const char* b);
#pragma intrinsic(strcmp)

struct Entry_140D5A2C0
{
    char pad00[0x78];
    const char* szName;                     // 0x78
};

struct Slot_140D5A2C0
{
    Entry_140D5A2C0* pEntry;
    void* pExtra;
};

inline void CopyName_140D5A2C0(char* pDest, const char* pSrc, unsigned int nMax)
{
    if (!pSrc)
        pSrc = "(null)";
    while (nMax--)
    {
        if (!(*pDest++ = *pSrc++))
            break;
    }
}

// A list of named entries that can look an entry up by name.
struct List_140D5A2C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsReady();
    char pad08[0x150];
    Slot_140D5A2C0* pSlots;                 // 0x158
    unsigned long long nSlots;              // 0x160

    bool FindIndex(int* pIndex, String_140035890 tName);
};

// 0x0000000140D5A2C0
bool List_140D5A2C0::FindIndex(int* pIndex, String_140035890 tName)
{
    if (!IsReady())
        return false;
    bool bFound = false;
    for (unsigned int i = 0; i < nSlots && !bFound; ++i)
    {
        char szName[0x100] = {};
        if (Entry_140D5A2C0* pEntry = pSlots[i].pEntry)
            CopyName_140D5A2C0(szName, pEntry->szName, sizeof(szName));
        if (!strcmp(szName, tName.pData))
        {
            *pIndex = i;
            bFound = true;
        }
    }
    return bFound;
}
