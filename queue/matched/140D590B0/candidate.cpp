// iblis: std:c++17
#include <new>
#include <string.h>
#include "D2R/Allocator.h"
struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() : pData(aBuffer), nCapacity(0x800000000000000Full) {}
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    ~String_140035890() { if (static_cast<long long>(nCapacity) >= 0) { char* pText = pData; sub_0000000140BB4BD0()->Free(pText); } }
};
struct System;
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
const char* FMOD_ErrorString(int nResult);   // 0x0000000140D57D50
#define LOG_FMOD_ERROR(szText, nResult) sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", szText, FMOD_ErrorString(nResult))
#define LOG_INTERNAL_ERROR(szText) sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", szText)
struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
struct Link
{
    Link* pNext;                            // 0x00
    Link* pPrevious;                        // 0x08
};
struct SystemList
{
    void* p00;                              // 0x00
    Link tHead;                             // 0x08
};
struct System
{
    char unk0x000[8];
    Link tLink;                             // 0x008
};
inline bool Contains(Link* pHead, Link* pTarget)
{
    Link* pLink = pHead->pNext;
    do
    {
        if (pLink == pTarget)
            return true;
        pLink = pLink->pNext;
    } while (pLink != pHead);
    return false;
}

// Checks that a system is one of those that exist.
inline int Validate(System* pSystem, System** ppSystem)
{
    if (!pSystem || !Contains(&static_cast<SystemList*>(g_0000000141998658->pFirst)->tHead, &pSystem->tLink))
        return 0x24;
    *ppSystem = pSystem;
    return 0;
}

struct Guid
{
    unsigned int nData1;
    unsigned short nData2;
    unsigned short nData3;
    unsigned char aData4[8];
};
// What is known of one of the machine's sound devices.
struct DriverInfo
{
    String_140035890 sName;                 // 0x00
    int nSpeakerMode = -1;                  // 0x28
    int nRate;                              // 0x2C
    bool bValid;                            // 0x30
    Guid tGuid;                             // 0x34
    unsigned int nCaps;                     // 0x44
    int nIndex;                             // 0x48
    int unk0x4C;                            // 0x4C
};
struct Array_140D5EBD0
{
    DriverInfo* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x0000000140D5EBD0
    void Clear()
    {
        DriverInfo* const pEnd = pData + nSize;
        for (DriverInfo* p = pData; p != pEnd; ++p)
            p->~DriverInfo();
        nSize = 0;
    }
    // Adds a cleared record: the string's constructor sets only what isn't 0 in an empty string.
    DriverInfo& Add()
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        DriverInfo* const p = new (memset(pData + nSize, 0, sizeof(DriverInfo))) DriverInfo;
        ++nSize;
        return *p;
    }
};
int sub_0000000140D7EE70(System* pThis, int* pnDrivers);   // 0x0000000140D7EE70
int sub_0000000140D7EF60(System* pThis, int nDriver, char* szName, int nLength, Guid* pGuid);   // 0x0000000140D7EF60
int sub_0000000140D8AB90(System* pSystem, int nDriver, unsigned int* pnCaps, int* pnRate, int* pnSpeakerMode);   // 0x0000000140D8AB90
extern const int g_00000001416B52B8[];   // 0x00000001416B52B8

// FMOD::System::getDriverCaps.
inline int GetDriverCaps(System* pThis, int nDriver, unsigned int* pnCaps, int* pnRate, int* pnSpeakerMode)
{
    System* pSystem;
    const int nResult = Validate(pThis, &pSystem);
    if (nResult != 0)
        return nResult;
    return sub_0000000140D8AB90(pSystem, nDriver, pnCaps, pnRate, pnSpeakerMode);
}
inline unsigned long long Length(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}
struct Owner_140D593E0
{
    char unk0x00[0x18];
    System* pSystem;                        // 0x18
};

// Lists the machine's sound devices.
// 0x0000000140D590B0
bool sub_0000000140D590B0(Owner_140D593E0* pOwner, Array_140D5EBD0* pDrivers)
{
    pDrivers->Clear();
    int nDrivers = 0;
    const int nResult = sub_0000000140D7EE70(pOwner->pSystem, &nDrivers);
    if (nResult != 0)
    {
        LOG_FMOD_ERROR("Could not find any audio output devices", nResult);
        return false;
    }
    pDrivers->Reserve(nDrivers);
    for (int nDriver = 0; nDriver < nDrivers; ++nDriver)
    {
        DriverInfo& tDriver = pDrivers->Add();
        char szName[0x800];
        Guid tGuid;
        int nFound = sub_0000000140D7EF60(pOwner->pSystem, nDriver, szName, sizeof(szName), &tGuid);
        if (nFound != 0)
        {
            LOG_FMOD_ERROR("FMOD  failed to get the driver info", nFound);
            continue;
        }
        tDriver.sName.assign(szName, Length(szName));
        tDriver.bValid = true;
        tDriver.nIndex = nDriver;
        tDriver.tGuid = tGuid;
        int nSpeakerMode;
        int nRate;
        unsigned int nCaps;
        nFound = GetDriverCaps(pOwner->pSystem, nDriver, &nCaps, &nRate, &nSpeakerMode);
        if (nFound != 0)
        {
            LOG_FMOD_ERROR("FMOD  failed to get the driver capabilities", nFound);
            continue;
        }
        tDriver.nSpeakerMode = g_00000001416B52B8[nSpeakerMode];
        tDriver.nRate = nRate;
        const unsigned int nHas = nCaps;
        if (nHas & 1)
            tDriver.nCaps |= 1;
        if (nHas & 2)
            tDriver.nCaps |= 2;
        if (nHas & 0x4000)
            tDriver.nCaps |= 8;
        if (nHas & 4)
            tDriver.nCaps |= 4;
        if (nHas & 8)
            tDriver.nCaps |= 0x10;
        if (nHas & 0x10)
            tDriver.nCaps |= 0x20;
        if (nHas & 0x20)
            tDriver.nCaps |= 0x40;
        if (nHas & 0x40)
            tDriver.nCaps |= 0x80;
        if (nHas & 0x80)
            tDriver.nCaps |= 0x100;
    }
    return true;
}
