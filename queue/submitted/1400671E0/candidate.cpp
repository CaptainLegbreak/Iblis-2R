#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern const char g_0000000141568C30[];   // 0x0000000141568C30
extern void* g_00000001419018F8;   // 0x00000001419018F8
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
void sub_0000000140251970(char* pOut, const char* szFirst, const char* szSecond, const char* szThird, const char* szFourth, const char* szFifth);   // 0x0000000140251970
struct MonsterData_1400671E0
{
    char pad00[0x32];
    unsigned short nName;                   // 0x32
    unsigned short nFirstName;              // 0x34
    unsigned short nLastName;               // 0x36
    unsigned short nTitle;                  // 0x38
    char pad3A[6];
    char* szFullName;                       // 0x40
};
struct Unit
{
    int dwUnitType;                         // 0x000
    char pad004[0xC];
    MonsterData_1400671E0* pMonsterData;    // 0x010
};
inline const char* GetString(unsigned short nKey, const char* szDefault) { return static_cast<const char*>(sub_0000000140477C70(nKey, const_cast<char*>(szDefault))); }
struct Allocator_1400671E0;
struct Table_1400671E0
{
    void* p00;                              // 0x00
    void* (*pfnAllocate)(Allocator_1400671E0* pThis, unsigned long long nSize, unsigned long long nAlignment);   // 0x08
};
struct Allocator_1400671E0
{
    Table_1400671E0* pTable;                // 0x00
};

// The name of a monster: its own one, or the one put together from the parts it was given, which is kept.
// 0x00000001400671E0
const char* sub_00000001400671E0(Unit* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    MonsterData_1400671E0* pData = pUnit->pMonsterData;
    if (!pData)
        return nullptr;
    const unsigned short nName = pData->nName;
    const unsigned short nFirstName = pData->nFirstName;
    if (nFirstName != 0xFFFF)
    {
        const char* szName;
        if (nName == 0xFFFF)
            szName = g_0000000141568C30;
        else
            szName = GetString(nName, g_0000000141568C30);
        const char* szFirst = GetString(nFirstName, g_0000000141568C30);
        const char* szLast = pData->nLastName == 0xFFFF ? g_0000000141568C30 : GetString(pData->nLastName, g_0000000141568C30);
        const char* szTitle = pData->nTitle == 0xFFFF ? nullptr : GetString(pData->nTitle, nullptr);
        char szFull[0x400];
        sub_0000000140251970(szFull, szName, szFirst, szLast, szTitle, nullptr);
        const unsigned long long nLength = strlen(szFull);
        if (pData->szFullName)
            sub_0000000140B3AC60()->Free(pData->szFullName);
        Allocator_1400671E0* pAllocator = reinterpret_cast<Allocator_1400671E0*>(sub_0000000140B3AC60());
        const unsigned long long nSize = nLength + 1;
        void* (*pfnAllocate)(Allocator_1400671E0*, unsigned long long, unsigned long long) = pAllocator->pTable->pfnAllocate;
        // non-original: the new text takes the variable of the name, which gives the original's register.
        szName = static_cast<char*>(pfnAllocate(pAllocator, nSize, 16));
        pData->szFullName = const_cast<char*>(szName);
        if (nSize)
        {
            memcpy(const_cast<char*>(szName), szFull, nLength);
            const_cast<char*>(szName)[nLength] = 0;
            szName = pData->szFullName;
        }
        return szName;
    }
    if (nName != 0xFFFF)
        return GetString(nName, static_cast<const char*>(g_00000001419018F8));
    return g_0000000141568C30;
}
