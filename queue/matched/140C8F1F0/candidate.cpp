// Binds the panel to the OfflineDifficultyScaling option and installs its change handler.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

struct Panel_140C7B7D0;
struct Setting_0000000140093760;
struct Binding_140C8F1F0
{
    char pad00[0x40];
    unsigned long long aHandler[5];         // 0x40
};
Binding_140C8F1F0* sub_0000000140C8D9A0(Panel_140C7B7D0* pPanel, unsigned long long nKey, Setting_0000000140093760* pSource, String_14007A040* pName);   // 0x0000000140C8D9A0
// iblis: differs this caller uses the binding it returns (its handler slot at +0x40)
Setting_0000000140093760* sub_0000000140099B10();   // 0x0000000140099B10

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_00000001407659D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001407659D0
extern void* g_00000001416AEE10[];   // 0x00000001416AEE10

struct Handler_140C8E130
{
    virtual void Destroy(int nFlags);
};
struct Function_140C8F1F0
{
    unsigned long long nTag;                // 0x00
    unsigned long long nWord1;
    unsigned long long nWord2;
    unsigned long long nWord3;
    unsigned long long nWord4;
    Function_140C8F1F0() { nTag = (unsigned long long)g_00000001416AEE10; }
    __forceinline ~Function_140C8F1F0()
    {
        Handler_140C8E130* p = (*(const unsigned char*)&nTag & 1) ? (Handler_140C8E130*)(nTag & ~1ULL) : (Handler_140C8E130*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

// 0x0000000140C8F1F0
void sub_0000000140C8F1F0(Panel_140C7B7D0* pPanel)
{
    if (!pPanel)
        return;
    String_14007A040 tName;
    sub_000000014005CDB0((String_1400357E0*)&tName, "OfflineDifficultyScaling", 0x18);
    Setting_0000000140093760* pSource = sub_0000000140099B10();
    unsigned long long nKey = sub_000000014005FAB0("etOfflineDifficultyScaling", 0xaf640e4c86024182ull);
    Binding_140C8F1F0* pBinding = sub_0000000140C8D9A0(pPanel, nKey, pSource, &tName);
    {
        Function_140C8F1F0 tHandler;
        sub_00000001407659D0(pBinding->aHandler, &tHandler.nTag);
    }
    if (!tName.bLocal)
    {
        char* pData = tName.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}
