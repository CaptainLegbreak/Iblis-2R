#include "D2R/BlzString.h"
extern "C" int __cdecl strcmp(const char* a, const char* b);
#pragma intrinsic(strcmp)

struct ChannelGroup
{
    char unk0x00[0x78];
    const char* szName;                     // 0x78
};
struct GroupPtr
{
    ChannelGroup* pGroup;                   // 0x00
    void* pRep;                             // 0x08
};
inline void CopyText(char* szTo, const char* szFrom, int& nSize)
{
    char c;
    do
    {
        if (nSize-- == 0)
            break;
        c = *szFrom;
        ++szFrom;
        *szTo = c;
        ++szTo;
    } while (c);
}
// FMOD::ChannelGroup::getName.
inline int GetName(ChannelGroup* pGroup, char* szName, int nSize)
{
    if (!pGroup)
        return 0x24;
    int nLeft = nSize;
    const char* szFrom = pGroup->szName;
    if (szFrom)
        CopyText(szName, szFrom, nLeft);
    else
        CopyText(szName, "(null)", nLeft);
    return 0;
}
struct Owner_140D593E0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual bool IsInitialized();           // 0x28
    char unk0x008[0x150];
    GroupPtr* pGroups;                      // 0x158
    unsigned long long nGroups;             // 0x160
};

// Finds the group of sounds that has a name.
// 0x0000000140D5A2C0
bool sub_0000000140D5A2C0(Owner_140D593E0* pOwner, int* pnGroup, String_140035890 sName)
{
    if (!pOwner->IsInitialized())
        return false;
    bool bFound = false;
    for (unsigned int nGroup = 0; nGroup < pOwner->nGroups && !bFound; ++nGroup)
    {
        char szName[0x100] = {};
        GetName(pOwner->pGroups[nGroup].pGroup, szName, sizeof(szName));
        if (strcmp(szName, sName.pData) == 0)
        {
            *pnGroup = nGroup;
            bFound = true;
        }
    }
    return bFound;
}
