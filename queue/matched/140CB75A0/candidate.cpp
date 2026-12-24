struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength);
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
inline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }

struct Text_00000001405F1C10;
struct History_00000001405F1C10;
void sub_00000001405F1C10(History_00000001405F1C10* pThis, const Text_00000001405F1C10* pText);   // 0x00000001405F1C10
void* sub_00000001405EE970();   // 0x00000001405EE970
struct Holder1401F0060;
Holder1401F0060* sub_00000001401F0060();   // 0x00000001401F0060
bool sub_00000001401F0550(Holder1401F0060* pHolder, const String_1400357E0* pText, int nMode);   // 0x00000001401F0550
struct Key_140B97840;
struct TextView_140B97840;
struct Owner_140B97840
{
    void Queue(const Key_140B97840& tKey, const TextView_140B97840& tText);   // 0x0000000140B97840
};
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void sub_00000001406172E0(char* pThis, bool bValue);   // 0x00000001406172E0
// iblis: differs the callee takes a bool: this site sets dl alone
struct Widget_140611D70;
void sub_0000000140611D70(Widget_140611D70* pRoot, bool bValue);   // 0x0000000140611D70

struct Input_140CB75A0
{
    char aUnknown000[0x558];
    const char* pText;                      // 0x558
    unsigned long long nLength;             // 0x560
};

struct Chat_140CB75A0
{
    char aUnknown000[0xC3A88];
    int nLines;                             // 0xC3A88
    char aUnknownC3A8C[0xC3AC0 - 0xC3A8C];
    char aMessage[1];                       // 0xC3AC0
};

inline void Send_140CB75A0(Key_140B97840* pMessage, String_1400357E0* pText)
{
    ((Owner_140B97840*)((char*)sub_0000000140B8B7B0() + 0x50B810))->Queue(*(const Key_140B97840*)pMessage, *(const TextView_140B97840*)((TextView_140B97840*)pText));
}

struct Panel_140CB75A0
{
    char aUnknown000[0x168];
    int nHistory;                           // 0x168
    Input_140CB75A0* pInput;                // 0x170
};

// Takes the text of the chat's input line: adds it to the history, runs it as a command or sends it as a message,
// then clears the line and closes its suggestions.
// 0x0000000140CB75A0
void sub_0000000140CB75A0(Panel_140CB75A0* pPanel)
{
    String_1400357E0 sText(pPanel->pInput->pText, pPanel->pInput->nLength);
    if (sText.nSize)
    {
        void* pHistory = sub_00000001405EE970();
        sub_00000001405F1C10((History_00000001405F1C10*)pHistory, (const Text_00000001405F1C10*)&sText);
        pPanel->nHistory = ((Chat_140CB75A0*)sub_00000001405EE970())->nLines - 1;
        Holder1401F0060* pHolder = sub_00000001401F0060();
        if (!sub_00000001401F0550(pHolder, &sText, 0))
        {
            Send_140CB75A0((Key_140B97840*)((Chat_140CB75A0*)sub_00000001405EE970())->aMessage, &sText);
        }
        sub_00000001406172E0((char*)pPanel->pInput, true);
        sub_0000000140611D70((Widget_140611D70*)pPanel->pInput, false);
    }
}
