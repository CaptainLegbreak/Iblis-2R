// Binds the panel to the OfflineDifficultyScaling option and installs its change handler.
struct String_140088E90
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct Panel_140CFE5D0;
struct Setting_00000001400A4060;
struct Binding_140D11C40
{
    char pad00[0x40];
    unsigned long long aHandler[5];         // 0x40
};
Binding_140D11C40* sub_0000000140D10360(Panel_140CFE5D0* pPanel, unsigned long long nKey, Setting_00000001400A4060* pSource, String_140088E90* pName);   // 0x0000000140D10360
// iblis: differs this caller uses the binding it returns (its handler slot at +0x40)
Setting_00000001400A4060* sub_00000001400AA6E0();   // 0x00000001400AA6E0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_00000001407D6AF0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001407D6AF0
extern void* g_000000014179C268[];   // 0x000000014179C268

struct Handler_140D10B40
{
    virtual void Destroy(int nFlags);
};
struct Function_140D11C40
{
    unsigned long long nTag;                // 0x00
    unsigned long long nWord1;
    unsigned long long nWord2;
    unsigned long long nWord3;
    unsigned long long nWord4;
    Function_140D11C40() { nTag = (unsigned long long)g_000000014179C268; }
    __forceinline ~Function_140D11C40()
    {
        Handler_140D10B40* p = (*(const unsigned char*)&nTag & 1) ? (Handler_140D10B40*)(nTag & ~1ULL) : (Handler_140D10B40*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

// 0x0000000140D11C40
void sub_0000000140D11C40(Panel_140CFE5D0* pPanel)
{
    if (!pPanel)
        return;
    String_140088E90 tName;
    sub_000000014005CDA0((String_140035890*)&tName, "OfflineDifficultyScaling", 0x18);
    Setting_00000001400A4060* pSource = sub_00000001400AA6E0();
    unsigned long long nKey = sub_00000001400649B0("etOfflineDifficultyScaling", 0xaf640e4c86024182ull);
    Binding_140D11C40* pBinding = sub_0000000140D10360(pPanel, nKey, pSource, &tName);
    {
        Function_140D11C40 tHandler;
        sub_00000001407D6AF0(pBinding->aHandler, &tHandler.nTag);
    }
    if (!tName.bLocal)
    {
        char* pData = tName.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
