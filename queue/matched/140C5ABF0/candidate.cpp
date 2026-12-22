struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_140C81110
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];                     // 0x18

    __forceinline String_140C81110() : pData(aInline), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline String_140C81110(const char* p)
    {
        sub_000000014005CDA0((String_140035890*)this, p, *p ? strlen(p) : 0);
    }
    __forceinline ~String_140C81110()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct String_000000014005D060
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10  negative: the local buffer
    char aBuffer[16];                   // 0x18

    String_000000014005D060()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = (long long)0x800000000000000F;
        pData[0] = 0;
    }
    ~String_000000014005D060()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount_p);   // 0x0000000140069E00

struct Command_140C81110;
bool sub_0000000140C81110(Command_140C81110* pCommand, String_140C81110* pName, void* pResult, unsigned long long nIndex);   // 0x0000000140C81110

struct Key_140C12500
{
    int nType;                          // 0x00
    String_000000014005D060 sSender;    // 0x08
};
struct TextView_140C12500;
struct Owner_140C12500
{
    void Queue(const Key_140C12500& tKey, const TextView_140C12500& tText);   // 0x0000000140C12500
};
struct Registry_140C062C0
{
    char _unk0x0[0x50BAC0];
    Owner_140C12500 tChat;              // 0x50BAC0
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

// Runs a chat command that names a sender and a text, and queues the text as a type 7 message from that sender.
// 0x0000000140C5ABF0
void sub_0000000140C5ABF0(Command_140C81110* pCommand)
{
    String_140C81110 sName;
    String_140C81110 sSender;
    const char* pText = nullptr;
    if (sub_0000000140C81110(pCommand, &sName, &sSender, reinterpret_cast<unsigned long long>(&pText)))
    {
        Key_140C12500 tKey;
        tKey.nType = 7;
        sub_0000000140069E00((String_140035890*)&tKey.sSender, sSender.pData, { sSender.nSize });
        String_140C81110 sText(pText);
        sub_0000000140C062C0()->tChat.Queue(tKey, *reinterpret_cast<const TextView_140C12500*>(&sText));
    }
}
