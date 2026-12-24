// 0x00000001412F6A60  takes the message, and when the owner's listener is set and neither flag is up, passes a copy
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10  negative: the text is in the string's own buffer
    void* aBuffer[2];                           // 0x18  the inline text (pointers: no /GS cookie)

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
    String_000000014005D040(const String_000000014005D040& other)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), other.pData, other.nSize);
    }
    ~String_000000014005D040()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Message_1412F6A60
{
    int nId;                                    // 0x00
    String_000000014005D040 tText;              // 0x08
    int n30;                                    // 0x30
    short w34;                                  // 0x34
};

struct Listener_1412F6A60
{
    virtual void Slot0();
    virtual void OnMessage(Message_1412F6A60 tMessage, unsigned long long nFirst, unsigned long long nSecond);   // slot 1
};

struct Owner_1412F6A60
{
    char aUnknown[0x248];
    bool b240;                                  // 0x240
    bool b241;                                  // 0x241
    char aUnknown242[6];
    Listener_1412F6A60* pListener;              // 0x248
};

struct Handler_1412F6A60
{
    void* pVtbl;
    Owner_1412F6A60* pOwner;                    // 0x08

    void sub_00000001412F6A60(Message_1412F6A60&& tIn, const unsigned long long& nFirst, const unsigned long long& nSecond);
};

// 0x00000001412F6A60
void Handler_1412F6A60::sub_00000001412F6A60(Message_1412F6A60&& tIn, const unsigned long long& nFirst,
    const unsigned long long& nSecond)
{
    unsigned long long nB = nSecond;
    unsigned long long nA = nFirst;
    Message_1412F6A60 tMessage(static_cast<Message_1412F6A60&&>(tIn));
    Owner_1412F6A60* pOwner_ = pOwner;
    Listener_1412F6A60* pListener = pOwner_->pListener;
    if (pListener && !pOwner_->b241 && !pOwner_->b240)
        pListener->OnMessage(tMessage, nA, nB);
}
