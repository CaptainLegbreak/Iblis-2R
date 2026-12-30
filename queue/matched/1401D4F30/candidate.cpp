#include <cstring>

struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
class IAllocator_1405E7EA0
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long, int);
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void Free(void*);
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char _unk0x04[0x40 - 0x04];
    D2UnitStrc* pCursorItem;                // 0x40
};
extern void* g_00000001419018F8;   // 0x00000001419018F8

void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
// noalias: the link had this function's body and knew what it can touch
__declspec(noalias) const char* StrGetStringByKey(const StringView_0000000140077380& tName);   // 0x0000000140477D70
char* sub_000000014008C9F0(char* szText, int nColor);   // 0x000000014008C9F0
void sub_0000000140157740(D2UnitStrc* pItem, char* szOut);   // 0x0000000140157740
int sub_000000014022D230(D2UnitStrc* pItem);   // 0x000000014022D230
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80

// A string with a buffer of its own; the capacity's top bit is set while the text is in it.
struct FixedString
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline FixedString() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; *pData = 0; }

    FixedString(const FixedString& tOther);
    void Append(const char* pText)
    {
        reinterpret_cast<String_1400357E0*>(this)->append(pText, *pText ? strlen(pText) : 0);
    }
};
inline const char* GetStringByName(const char* szName, unsigned long long nLength)
{
    StringView_0000000140077380 tName = { szName, nLength };
    return StrGetStringByKey(tName);
}
inline const char* GetStringByView(const StringView_0000000140077380& tName) { return StrGetStringByKey(tName); }
inline const char* GetString(unsigned short nIndex) { return static_cast<const char*>(sub_0000000140477C70(nIndex, g_00000001419018F8)); }
inline void CopyText(char* szDest, const char* szSource, size_t nSize)
{
    const size_t nSource = strlen(szSource);
    const size_t nLength = nSource < nSize - 1 ? nSource : nSize - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}
inline D2UnitStrc* INVENTORY_GetCursorItem(D2InventoryStrc* pInventory)
{
    if (pInventory && pInventory->dwSignature == 0x1020304)
        return pInventory->pCursorItem;
    return nullptr;
}
inline unsigned int UNITS_GetClassId(const D2UnitStrc* pUnit) { if (!pUnit) return 0xFFFFFFFFu; return pUnit->dwClassId; }


// The text over an item that belongs in a slot: who it suits, in red for another class, and its requirements.
// 0x00000001401D4F30
FixedString sub_00000001401D4F30(D2UnitStrc* pPlayer, D2InventoryStrc* pInventory, D2UnitStrc* pItem)
{
    FixedString tText;
    if (pInventory && !INVENTORY_GetCursorItem(pInventory) && pItem)
    {
        char szTitle[0x400] = {};
        char szClass[0x400] = {};
        char szStats[0x400] = {};
        const char* szNewline = GetStringByName("newline", 7);
        int nColor = 0;
        CopyText(szTitle, GetStringByName("ItemStats1b", 11), sizeof(szTitle));
        tText.Append(sub_000000014008C9F0(szTitle, 1));
        tText.Append(szNewline);
        const int nClass = sub_000000014022D230(pItem);
        if (nClass != 8)
        {
            sub_0000000140B4BB80(szClass, sizeof(szClass), GetString((unsigned short)(nClass + 0x2AA5)));
            sub_0000000140B4BB80(szClass, sizeof(szClass), szNewline);
            if ((int)UNITS_GetClassId(pPlayer) != nClass)
                nColor = 1;
        }
        tText.Append(sub_000000014008C9F0(szClass, nColor));
        sub_0000000140157740(pItem, szStats);
        sub_000000014008C9F0(szStats, 0);
        tText.Append(szStats);
    }
    return tText;
}
