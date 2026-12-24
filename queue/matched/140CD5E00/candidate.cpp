// iblis: std:c++17
#include <atomic>
#include <new>
#include "D2R/Allocator.h"
struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength);
    String_1400357E0(const String_1400357E0& tOther);   // never called: the argument is built in place
    __forceinline ~String_1400357E0() { if (static_cast<long long>(nCapacity) >= 0) { char* pText = pData; sub_0000000140B3AC60()->Free(pText); } }
};
// The string's constructor, without the pointer it returns: link-time code generation dropped what no caller reads.
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
inline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
struct System;
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
const char* FMOD_ErrorString(int nResult);   // 0x0000000140CD3AF0
#define LOG_FMOD_ERROR(szText, nResult) sub_0000000140B57020("SoundEngine", 4, "<>", 0, "%s %s", szText, FMOD_ErrorString(nResult))
#define LOG_INTERNAL_ERROR(szText) sub_0000000140B57020("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", szText)
struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };
extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8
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
    char unk0x018[0x7D0];
    void* p7E8;                             // 0x7E8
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
    if (!pSystem || !Contains(&static_cast<SystemList*>(g_00000001418A95B8->pFirst)->tHead, &pSystem->tLink))
        return 0x24;
    *ppSystem = pSystem;
    return 0;
}

// The shared pointer's control block.
struct RefCount
{
    virtual ~RefCount() {}                  // 0x00000001400784A0
    virtual void* GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses{ 1 };           // 0x08
    std::atomic<long> nWeaks{ 1 };          // 0x0C

    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};
struct ChannelGroup;
// A control block that hands its pointer to a function when the last user is gone.
struct GroupRefCount : RefCount
{
    ChannelGroup* pGroup;                   // 0x10
    void (*pfnDelete)(ChannelGroup* pGroup);   // 0x18

    GroupRefCount(ChannelGroup* p, void (*pfn)(ChannelGroup* pGroup)) : pGroup(p), pfnDelete(pfn) {}
    void* GetDeleter() override;            // 0x0000000140378310
    void Destroy() override;                // 0x0000000140378300
    void DeleteThis() override;             // 0x00000001400785D0
};
void sub_0000000140CD3FA0(ChannelGroup* pGroup);   // 0x0000000140CD3FA0
// iblis: differs its own unit names the group by its local view
struct GroupPtr
{
    ChannelGroup* pGroup;                   // 0x00
    RefCount* pRep;                         // 0x08

    GroupPtr(ChannelGroup* p, void (*pfn)(ChannelGroup* pGroup))
    {
        pGroup = p;
        void* const pMemory = GetAllocator()->Allocate(sizeof(GroupRefCount), 0x10);
        if (!pMemory)
            pRep = static_cast<RefCount*>(pMemory);
        else
            pRep = new (pMemory) GroupRefCount(p, pfn);
    }
    ~GroupPtr()
    {
        if (pRep && pRep->nUses.fetch_sub(1) == 1)
        {
            RefCount* const pOld = pRep;
            pOld->Destroy();
            if (pOld->nWeaks.fetch_sub(1) - 1 == 0)
                pRep->DeleteThis();
        }
    }
};
struct Entry_140CDAFE0;
struct GroupList
{
    GroupPtr* pData;                        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Entry_140CDAFE0& EmplaceBack(const GroupPtr& tGroup);   // 0x0000000140CDAFE0
};
int sub_0000000140D0A480(System* pSystem, const char* szName, ChannelGroup** ppGroup, bool b4);   // 0x0000000140D0A480

// FMOD::System::createChannelGroup.
inline int CreateChannelGroup(System* pThis, const char* szName, ChannelGroup** ppGroup)
{
    System* pSystem;
    const int nResult = Validate(pThis, &pSystem);
    if (nResult != 0)
        return nResult;
    if (pSystem->p7E8)
        return sub_0000000140D0A480(pSystem, szName, ppGroup, true);
    const int nCreated = sub_0000000140D0A480(pSystem, szName, ppGroup, false);
    if (nCreated != 0)
        return nCreated;
    return 0;
}
struct Owner_140CD5180
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual bool IsInitialized();           // 0x28
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual bool FindGroup(int* pnGroup, String_1400357E0 sName);   // 0x70
    char unk0x008[0x10];
    System* pSystem;                        // 0x018
    char unk0x020[0x138];
    GroupList tGroups;                      // 0x158
};

// Makes a group of sounds with a name that no other has.
// 0x0000000140CD5E00
bool sub_0000000140CD5E00(Owner_140CD5180* pOwner, int* pnGroup, String_1400357E0 sName)
{
    if (!pOwner->IsInitialized())
    {
        LOG_INTERNAL_ERROR("FMOD is not initialized, read SoundEngine.h for how to setup the engine");
        return false;
    }
    int nFound = 0;
    if (sName.nSize != 0 && !pOwner->FindGroup(&nFound, { sName.pData, sName.nSize }))
    {
        ChannelGroup* pGroup = nullptr;
        const int nResult = CreateChannelGroup(pOwner->pSystem, sName.pData, &pGroup);
        if (nResult == 0)
        {
            GroupPtr tGroup(pGroup, sub_0000000140CD3FA0);
            pOwner->tGroups.EmplaceBack(tGroup);
            *pnGroup = static_cast<int>(pOwner->tGroups.nSize) - 1;
            return true;
        }
        LOG_FMOD_ERROR("Could not create the channel group", nResult);
    }
    return false;
}
