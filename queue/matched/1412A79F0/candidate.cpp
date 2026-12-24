struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct WString_1412A79F0
{
    wchar_t* pData;                         // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
    wchar_t aInline[16];                     // 0x18

    ~WString_1412A79F0()
    {
        if (!bInline)
        {
            wchar_t* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
void sub_00000001409B9FE0(WString_1412A79F0* pThis, const wchar_t* pText, unsigned long long nLength);   // 0x00000001409B9FE0

extern const wchar_t g_00000001416873AC[];   // 0x00000001416873AC

struct Target_1412A79F0;
void sub_00000001412A6F90(Target_1412A79F0* pTarget, const WString_1412A79F0* pText);   // 0x00000001412A6F90

struct Object_1412A79F0
{
    void* pVtbl;                            // 0x00
    Target_1412A79F0* pTarget;              // 0x08
};

// Passes the fixed text, as a temporary string, to the target at +8.
// 0x00000001412A79F0
void sub_00000001412A79F0(Object_1412A79F0* pThis)
{
    WString_1412A79F0 tText;
    sub_00000001409B9FE0(&tText, g_00000001416873AC, 0);
    sub_00000001412A6F90(pThis->pTarget, &tText);
}
