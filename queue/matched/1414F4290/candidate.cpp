// Runs the transfer handles once ("ProcessHandles" names the scope): lets the multi handle at +8 perform, polls
// 0x1414DDBA0 when it reports work, then runs the follow-up steps 0x1414F4360 and 0x1414F3950.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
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
int sub_0000000140B79470(void* pMulti, int* pRunning);   // 0x0000000140B79470
int sub_00000001414DDBA0();   // 0x00000001414DDBA0

struct Owner_1414F3950
{
    void* pVtbl;                            // 0x00
    void* pMulti;                           // 0x08

    bool sub_00000001414F3950();   // 0x00000001414F3950
};
// iblis: differs only the members this function touches are spelled out
void sub_00000001414F4360(Owner_1414F3950* pOwner);   // 0x00000001414F4360

// 0x00000001414F4290
void sub_00000001414F4290(Owner_1414F3950* pOwner)
{
    int nRunning = 0;
    String_140088E90 tScope;
    sub_000000014005CDA0((String_140035890*)&tScope, "ProcessHandles", 14);
    if (sub_0000000140B79470(pOwner->pMulti, &nRunning) && sub_00000001414DDBA0())
        sub_00000001414DDBA0();
    if (!tScope.bLocal)
    {
        char* pData = tScope.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    sub_00000001414F4360(pOwner);
    pOwner->sub_00000001414F3950();
}
