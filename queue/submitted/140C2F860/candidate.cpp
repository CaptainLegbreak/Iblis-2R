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
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The empty string.
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Owner_140C2F860
{
    char unk0x00[0xC0];
    char sText[0x28];                       // 0xC0 (a string)
};

struct State_140C2F860
{
    int nState;                             // 0x00
    bool bBusy;                             // 0x04
    char unk0x05[0x18 - 0x05];
    Owner_140C2F860* pOwner;                // 0x18
};

// Ends the request when it failed or was waiting (state 5): clears the busy flag and the owner's text, then sets the
// state to 6 on an error, 0 otherwise.
// 0x0000000140C2F860
void sub_0000000140C2F860(State_140C2F860* pState, const int* pError)
{
    if (*pError == 0 && pState->nState != 5)
        return;
    pState->bBusy = false;
    Owner_140C2F860* pOwner = pState->pOwner;
    {
        String_140035890 tEmpty;
        sub_000000014005CDA0(&tEmpty, g_00000001415F6C40, 0);
        sub_0000000140069E00(pOwner->sText, tEmpty.pData, tEmpty.nSize);
    }
    pState->nState = *pError ? 6 : 0;
}
