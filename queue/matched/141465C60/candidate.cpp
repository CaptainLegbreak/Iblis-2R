// Runs the transfer handles once ("ProcessHandles" names the scope): lets the multi handle at +8 perform, polls
// 0x14144F570 when it reports work, then runs the follow-up steps 0x141465D30 and 0x141465320.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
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
int sub_0000000140AFF500(void* pMulti, int* pRunning);   // 0x0000000140AFF500
int sub_000000014144F570();   // 0x000000014144F570

struct Owner_141465320
{
    void* pVtbl;                            // 0x00
    void* pMulti;                           // 0x08

    bool sub_0000000141465320();   // 0x0000000141465320
};
// iblis: differs only the members this function touches are spelled out
void sub_0000000141465D30(Owner_141465320* pOwner);   // 0x0000000141465D30

// 0x0000000141465C60
void sub_0000000141465C60(Owner_141465320* pOwner)
{
    int nRunning = 0;
    String_14007A040 tScope;
    sub_000000014005CDB0((String_1400357E0*)&tScope, "ProcessHandles", 14);
    if (sub_0000000140AFF500(pOwner->pMulti, &nRunning) && sub_000000014144F570())
        sub_000000014144F570();
    if (!tScope.bLocal)
    {
        char* pData = tScope.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    sub_0000000141465D30(pOwner);
    pOwner->sub_0000000141465320();
}
