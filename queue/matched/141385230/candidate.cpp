// 0x0000000141385230  takes the message, and when the owner's listener is set and neither flag is up, passes a copy
// of it with the two values to the listener's slot 1; the taken string is freed at the end
// iblis: std:c++17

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

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10  negative: the text is in the string's own buffer
    void* aBuffer[2];                           // 0x18  the inline text (pointers: no /GS cookie)

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
    String_000000014005D060(const String_000000014005D060& other)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), other.pData, other.nSize);
    }
    ~String_000000014005D060()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Message_141385230
{
    int nId;                                    // 0x00
    String_000000014005D060 tText;              // 0x08
    int n30;                                    // 0x30
    short w34;                                  // 0x34
};

struct Listener_141385230
{
    virtual void Slot0();
    virtual void OnMessage(Message_141385230 tMessage, unsigned long long nFirst, unsigned long long nSecond);   // slot 1
};

struct Owner_141385230
{
    char aUnknown[0x240];
    bool b240;                                  // 0x240
    bool b241;                                  // 0x241
    char aUnknown242[6];
    Listener_141385230* pListener;              // 0x248
};

struct Handler_141385230
{
    void* pVtbl;
    Owner_141385230* pOwner;                    // 0x08

    void sub_0000000141385230(Message_141385230&& tIn, const unsigned long long& nFirst, const unsigned long long& nSecond);
};

// 0x0000000141385230
void Handler_141385230::sub_0000000141385230(Message_141385230&& tIn, const unsigned long long& nFirst,
    const unsigned long long& nSecond)
{
    unsigned long long nB = nSecond;
    unsigned long long nA = nFirst;
    Message_141385230 tMessage(static_cast<Message_141385230&&>(tIn));
    Owner_141385230* pOwner_ = pOwner;
    Listener_141385230* pListener = pOwner_->pListener;
    if (pListener && !pOwner_->b241 && !pOwner_->b240)
        pListener->OnMessage(tMessage, nA, nB);
}
