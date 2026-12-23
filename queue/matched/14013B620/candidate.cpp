extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100

struct Label_14013B620
{
    char unk0x00[0x08];
    char nKind;                         // 0x08
};
extern int g_0000000141ED9DE4;   // 0x0000000141ED9DE4
Label_14013B620* sub_00000001402E0790(const char* szText, int nParam);   // 0x00000001402E0790

struct Owner_14013B620
{
    char unk0x00[0xF8];
    Label_14013B620* pLabel;            // 0xF8
};

// Replaces the owner's label with one built from the text (freeing the old one); empty text just frees it.
// 0x000000014013B620
void sub_000000014013B620(Owner_14013B620* pOwner, const char* szText, int nKind)
{
    if (!pOwner)
        return;
    if (!strlen(szText))
    {
        Label_14013B620* pOld = pOwner->pLabel;
        if (pOld)
        {
            sub_00000001407D0100();
            reinterpret_cast<IAllocator*>((char*)&allocator)->Free(pOld);
        }
        pOwner->pLabel = nullptr;
        return;
    }
    Label_14013B620* pLabel = sub_00000001402E0790(szText, g_0000000141ED9DE4);
    pLabel->nKind = static_cast<char>(nKind);
    Label_14013B620* pOld = pOwner->pLabel;
    if (pOld)
    {
        sub_00000001407D0100();
        reinterpret_cast<IAllocator*>((char*)&allocator)->Free(pOld);
    }
    pOwner->pLabel = pLabel;
}
