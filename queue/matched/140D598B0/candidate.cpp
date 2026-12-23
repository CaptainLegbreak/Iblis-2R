// iblis: std:c++17
#include <string.h>
struct Object_140D7F150;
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
struct Object_140D7F150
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
inline int Validate(Object_140D7F150* pSystem, Object_140D7F150** ppSystem)
{
    if (!pSystem || !Contains(&static_cast<SystemList*>(g_0000000141998658->pFirst)->tHead, &pSystem->tLink))
        return 0x24;
    *ppSystem = pSystem;
    return 0;
}

struct Buffer_14064AA80
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};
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
    Buffer_14064AA80 tName;                  // 0x00
    char aName[16];                         // 0x18
    int nSpeakerMode;                  // 0x28
    int nRate;                              // 0x2C
    bool bValid;                            // 0x30
    Guid tGuid;                             // 0x34
    unsigned int nCaps;                     // 0x44
    int nIndex;                             // 0x48
    int unk0x4C;                            // 0x4C
};
struct Array_14064AA80
{
    DriverInfo* pData;                      // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative: storage not owned
};
void sub_000000014064AA80(Array_14064AA80* pArray);   // 0x000000014064AA80
// A list of devices with room for 32 of its own.
struct alignas(16) DriverList : Array_14064AA80
{
    alignas(8) char aStorage[32 * sizeof(DriverInfo)];   // 0x18

    DriverList()
    {
        pData = reinterpret_cast<DriverInfo*>(aStorage);
        nCount = 0;
        nCapacity = 0x8000000000000020ull;
    }
    ~DriverList() { sub_000000014064AA80(this); }
};
int sub_0000000140D8ADB0(Object_140D7F150* pSystem, int nDriver);   // 0x0000000140D8ADB0
int sub_0000000140D8B130(Object_140D7F150* pSystem, int nSpeakerMode);   // 0x0000000140D8B130
extern const int g_00000001416B52A0[];   // 0x00000001416B52A0

// FMOD::Object_140D7F150::setDriver.
inline int SetDriver(Object_140D7F150* pThis, int nDriver)
{
    Object_140D7F150* pSystem;
    const int nResult = Validate(pThis, &pSystem);
    if (nResult != 0)
        return nResult;
    return sub_0000000140D8ADB0(pSystem, nDriver);
}
// FMOD::Object_140D7F150::setSpeakerMode.
inline int SetSpeakerMode(Object_140D7F150* pThis, int nSpeakerMode)
{
    Object_140D7F150* pSystem;
    const int nResult = Validate(pThis, &pSystem);
    if (nResult != 0)
        return nResult;
    return sub_0000000140D8B130(pSystem, nSpeakerMode);
}
inline bool operator==(const Guid& t1, const Guid& t2)
{
    return memcmp(&t1, &t2, sizeof(Guid)) == 0;
}
inline DriverInfo* Find(DriverInfo* pFirst, DriverInfo* pLast, const Guid& tGuid)
{
    while (pFirst != pLast && !(tGuid == pFirst->tGuid))
        ++pFirst;
    return pFirst;
}
struct Owner_140D593E0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual bool IsInitialized();           // 0x28
    virtual bool GetDrivers(Array_14064AA80* pDrivers);   // 0x30
    char unk0x08[0x10];
    Object_140D7F150* pSystem;                        // 0x18
    char unk0x20[0x78];
    int nDriver;                            // 0x98
    Guid tDriver;                           // 0x9C
};

// Makes the sound come out of another device; if its number is out of date, the device last used is looked up again.
// 0x0000000140D598B0
bool sub_0000000140D598B0(Owner_140D593E0* pOwner, int nDriver)
{
    if (!pOwner->IsInitialized())
    {
        LOG_INTERNAL_ERROR("FMOD is not initialized, read SoundEngine.h for how to setup the engine");
        return false;
    }
    DriverList tDrivers;
    pOwner->GetDrivers(&tDrivers);
    int nResult = SetDriver(pOwner->pSystem, nDriver);
    if (nResult != 0)
    {
        if (nResult == 0x3C)
        {
            DriverInfo* pFound = tDrivers.pData;
            pFound = Find(pFound, tDrivers.pData + tDrivers.nCount, pOwner->tDriver);
            if (pFound != tDrivers.pData + tDrivers.nCount)
            {
                nDriver = static_cast<int>(pFound - tDrivers.pData);
                nResult = SetDriver(pOwner->pSystem, nDriver);
            }
        }
        if (nResult != 0)
        {
            LOG_FMOD_ERROR("Could not set the output device; is it invalid or was it unplugged?", nResult);
            return false;
        }
    }
    pOwner->nDriver = nDriver;
    if (static_cast<unsigned long long>(nDriver) < tDrivers.nCount)
    {
        pOwner->tDriver = tDrivers.pData[nDriver].tGuid;
        nResult = SetSpeakerMode(pOwner->pSystem, g_00000001416B52A0[tDrivers.pData[nDriver].nSpeakerMode]);
        if (nResult != 0)
            LOG_FMOD_ERROR("Failed to switch to the desired driver's speaker mode", nResult);
    }
    return true;
}
