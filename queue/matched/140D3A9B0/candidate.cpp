struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890(const char* pText, unsigned long long nLength);
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
inline String_140035890::String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }

struct Text_00000001406615D0;
struct History_00000001406615D0;
void sub_00000001406615D0(History_00000001406615D0* pThis, const Text_00000001406615D0* pText);   // 0x00000001406615D0
void* sub_000000014065E330();   // 0x000000014065E330
struct Holder140234DB0;
Holder140234DB0* sub_0000000140234DB0();   // 0x0000000140234DB0
bool sub_00000001402352A0(Holder140234DB0* pHolder, const String_140035890* pText, int nMode);   // 0x00000001402352A0
struct Key_140C12500;
struct TextView_140C12500;
struct Owner_140C12500
{
    void Queue(const Key_140C12500& tKey, const TextView_140C12500& tText);   // 0x0000000140C12500
};
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140686CC0(char* pThis, bool bValue);   // 0x0000000140686CC0
// iblis: differs the callee takes a bool: this site sets dl alone
struct Widget_140681720;
void sub_0000000140681720(Widget_140681720* pRoot, bool bValue);   // 0x0000000140681720

struct Input_140D3A9B0
{
    char aUnknown000[0x558];
    const char* pText;                      // 0x558
    unsigned long long nLength;             // 0x560
};

struct Chat_140D3A9B0
{
    char aUnknown000[0xC3A88];
    int nLines;                             // 0xC3A88
    char aUnknownC3A8C[0xC3AC0 - 0xC3A8C];
    char aMessage[1];                       // 0xC3AC0
};

inline void Send_140D3A9B0(Key_140C12500* pMessage, String_140035890* pText)
{
    ((Owner_140C12500*)((char*)sub_0000000140C062C0() + 0x50BAC0))->Queue(*(const Key_140C12500*)pMessage, *(const TextView_140C12500*)((TextView_140C12500*)pText));
}

struct Panel_140D3A9B0
{
    char aUnknown000[0x168];
    int nHistory;                           // 0x168
    Input_140D3A9B0* pInput;                // 0x170
};

// Takes the text of the chat's input line: adds it to the history, runs it as a command or sends it as a message,
// then clears the line and closes its suggestions.
// 0x0000000140D3A9B0
void sub_0000000140D3A9B0(Panel_140D3A9B0* pPanel)
{
    String_140035890 sText(pPanel->pInput->pText, pPanel->pInput->nLength);
    if (sText.nSize)
    {
        void* pHistory = sub_000000014065E330();
        sub_00000001406615D0((History_00000001406615D0*)pHistory, (const Text_00000001406615D0*)&sText);
        pPanel->nHistory = ((Chat_140D3A9B0*)sub_000000014065E330())->nLines - 1;
        Holder140234DB0* pHolder = sub_0000000140234DB0();
        if (!sub_00000001402352A0(pHolder, &sText, 0))
        {
            Send_140D3A9B0((Key_140C12500*)((Chat_140D3A9B0*)sub_000000014065E330())->aMessage, &sText);
        }
        sub_0000000140686CC0((char*)pPanel->pInput, true);
        sub_0000000140681720((Widget_140681720*)pPanel->pInput, false);
    }
}
