#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern const char g_0000000141568C30[];   // 0x0000000141568C30
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    void Set(const char* pText) { assign(pText, *pText ? strlen(pText) : 0); }
};
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_0000000140C37AF0();   // 0x0000000140C37AF0
struct TypeInfo_140C42550
{
    char pad00[0x10];
    TypeInfo_140C42550* pBase;              // 0x10
};
struct Widget_140C42550
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50();
    virtual TypeInfo_140C42550* GetType();  // 0x58
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88(); virtual void vf90(); virtual void vf98();
    virtual void vfA0(); virtual void vfA8(); virtual void vfB0();
    virtual void Refresh();                 // 0xB8

    bool IsA(const void* pType)
    {
        for (TypeInfo_140C42550* p = GetType(); p; p = p->pBase)
            if (p == pType)
                return true;
        return false;
    }
    bool IsHovered() const;

    const char* szName;                     // 0x08
    char pad10[0x48];
    Widget_140C42550** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
};
struct Input_140C42550
{
    char pad000[0x190];
    Widget_140C42550* pHovered;             // 0x190
};
struct UI
{
    char pad000[0xD0];
    Input_140C42550* group;                // 0x0D0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
inline bool Widget_140C42550::IsHovered() const { return g_0000000141E076A8->group->pHovered == this; }
inline Widget_140C42550* CastEntry(Widget_140C42550* p) { return p && p->IsA(sub_0000000140C37AF0()) ? p : nullptr; }

struct Sub_140C42550;
void sub_0000000140C96360(Sub_140C42550* pPanel);   // 0x0000000140C96360
void sub_0000000140C95A20(Sub_140C42550* pPanel);   // 0x0000000140C95A20
void sub_0000000140C95F80(Sub_140C42550* pPanel);   // 0x0000000140C95F80
struct Model_140C42550
{
    char pad00[0x8A];
    unsigned char nMode;                    // 0x8A
    char pad8B[0x5];
    void* pData;                            // 0x90

    void Update()
    {
        if (!pData)
            return;
        switch (nMode)
        {
        case 1:
            sub_0000000140C95A20(reinterpret_cast<Sub_140C42550*>(this));
            break;
        case 0:
            sub_0000000140C96360(reinterpret_cast<Sub_140C42550*>(this));
            break;
        case 2:
            sub_0000000140C95F80(reinterpret_cast<Sub_140C42550*>(this));
            break;
        }
    }
};
struct Owner_140C42550
{
    char pad000[0x1A0];
    Widget_140C42550* pList;                // 0x1A0
    char pad1A8[0x58];
    Model_140C42550 tModel;                 // 0x200
};
struct Object_143EE9850;
void sub_0000000140C426E0(Object_143EE9850* pOwner);   // 0x0000000140C426E0

// Fills the chronicle's list again; notes the name of the entry under the cursor before that.
// 0x0000000140C42550
void sub_0000000140C42550(Owner_140C42550* pOwner)
{
    String_1400357E0 tName(g_0000000141568C30, 0);
    Widget_140C42550* pList = pOwner->pList;
    Widget_140C42550** ppChild = pList->ppChildren;
    for (Widget_140C42550** ppEnd = pList->ppChildren + pList->nChildren; ppChild != ppEnd; ++ppChild)
    {
        Widget_140C42550* pEntry = CastEntry(*ppChild);
        if (pEntry && pEntry->IsHovered())
        {
            tName.Set(pEntry->szName);
            break;
        }
    }
    pOwner->tModel.Update();
    pOwner->pList->Refresh();
    sub_0000000140C426E0(reinterpret_cast<Object_143EE9850*>(pOwner));
}
