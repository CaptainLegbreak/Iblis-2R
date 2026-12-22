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

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_140236B00
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];             // 0x18

    String_140236B00(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    String_140236B00(const String_140236B00& tOther) { sub_000000014005CDA0((String_140035890*)this, tOther.pData, tOther.nSize); }
    ~String_140236B00()
    {
        if ((nCapacity & 0x8000000000000000ULL) == 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Message_140236B00
{
    int nKind;                      // 0x00
    String_140236B00 tText;         // 0x08
};

struct Key_140C12500;
struct TextView_140C12500;

struct Owner_140C12500
{
    void Queue(const Key_140C12500& tKey, const TextView_140C12500& tText);   // 0x0000000140C12500
};

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
bool sub_0000000140C22830(void* pThis, int nArg);   // 0x0000000140C22830
// iblis: differs this caller passes a second argument (edx = 1) that the body never reads
void* sub_000000014065E330();   // 0x000000014065E330
void sub_000000014065F740(void* pThis, Message_140236B00 tMessage, bool bFlag);   // 0x000000014065F740
extern Message_140236B00 g_0000000141D23AE8;   // 0x0000000141D23AE8

// Clears the standing message, in the queue and in the other listener, when that is allowed.
// 0x0000000140D3AAC0
void sub_0000000140D3AAC0()
{
    if (sub_0000000140C22830((char*)sub_0000000140C062C0() + 0x545490, 1))
    {
        {
            String_140236B00 tEmpty("", 0);
            ((Owner_140C12500*)((char*)sub_0000000140C062C0() + 0x50BAC0))->Queue((const Key_140C12500&)g_0000000141D23AE8, (const TextView_140C12500&)tEmpty);
        }
        void* pListener = sub_000000014065E330();
        sub_000000014065F740(pListener, g_0000000141D23AE8, true);
    }
}
