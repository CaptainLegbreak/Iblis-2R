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

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_1401F1DB0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];             // 0x18

    String_1401F1DB0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    String_1401F1DB0(const String_1401F1DB0& tOther) { sub_000000014005CDB0((String_1400357E0*)this, tOther.pData, tOther.nSize); }
    ~String_1401F1DB0()
    {
        if ((nCapacity & 0x8000000000000000ULL) == 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Message_1401F1DB0
{
    int nKind;                      // 0x00
    String_1401F1DB0 tText;         // 0x08
};

struct Key_140B97840;
struct TextView_140B97840;

struct Owner_140B97840
{
    void Queue(const Key_140B97840& tKey, const TextView_140B97840& tText);   // 0x0000000140B97840
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
bool sub_0000000140BA7B60(void* pThis, int nArg);   // 0x0000000140BA7B60
// iblis: differs this caller passes a second argument (edx = 1) that the body never reads
void* sub_00000001405EE970();   // 0x00000001405EE970
void sub_00000001405EFD80(void* pThis, Message_1401F1DB0 tMessage, bool bFlag);   // 0x00000001405EFD80
extern Message_1401F1DB0 g_0000000141C348C8;   // 0x0000000141C348C8

// Clears the standing message, in the queue and in the other listener, when that is allowed.
// 0x0000000140CB76B0
void sub_0000000140CB76B0()
{
    if (sub_0000000140BA7B60((char*)sub_0000000140B8B7B0() + 0x544FC0, 1))
    {
        {
            String_1401F1DB0 tEmpty("", 0);
            ((Owner_140B97840*)((char*)sub_0000000140B8B7B0() + 0x50B810))->Queue((const Key_140B97840&)g_0000000141C348C8, (const TextView_140B97840&)tEmpty);
        }
        void* pListener = sub_00000001405EE970();
        sub_00000001405EFD80(pListener, g_0000000141C348C8, true);
    }
}
