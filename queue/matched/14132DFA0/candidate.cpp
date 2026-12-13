struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct WString_14132DFA0
{
    wchar_t* pData;                         // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
    wchar_t aInline[16];                     // 0x18

    ~WString_14132DFA0()
    {
        if (!bInline)
        {
            wchar_t* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
void sub_0000000140A2CBF0(WString_14132DFA0* pThis, const wchar_t* pText, unsigned long long nLength);   // 0x0000000140A2CBF0

extern const wchar_t g_00000001417745C8[];   // 0x00000001417745C8

struct Target_14132DFA0;
void sub_000000014132D540(Target_14132DFA0* pTarget, const WString_14132DFA0* pText);   // 0x000000014132D540

struct Object_14132DFA0
{
    void* pVtbl;                            // 0x00
    Target_14132DFA0* pTarget;              // 0x08
};

// Passes the fixed text, as a temporary string, to the target at +8.
// 0x000000014132DFA0
void sub_000000014132DFA0(Object_14132DFA0* pThis)
{
    WString_14132DFA0 tText;
    sub_0000000140A2CBF0(&tText, g_00000001417745C8, 0);
    sub_000000014132D540(pThis->pTarget, &tText);
}
