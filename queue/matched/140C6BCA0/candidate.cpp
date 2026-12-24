// Returns a copy of the name string reached through +0x1A8 -> +0x08, or an empty string.
#include <new>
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

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000F;
        pData[0] = 0;
    }

    String_1400357E0(const String_1400357E0& tOther)
    {
        sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
    }

    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Named_140C6BCA0
{
    char _pad00[0x18];
    String_1400357E0 sName;         // 0x18
};

struct Link_140C6BCA0
{
    void* p00;                      // 0x00
    Named_140C6BCA0* pNamed;        // 0x08
};

struct Object_140C6BCA0
{
    char _pad000[0x1A8];
    Link_140C6BCA0* pLink;          // 0x1A8
};

// 0x0000000140C6BCA0
String_1400357E0* sub_0000000140C6BCA0(Object_140C6BCA0* pThis, String_1400357E0* pOut)
{
    new (pOut) String_1400357E0((pThis->pLink && pThis->pLink->pNamed) ? String_1400357E0(pThis->pLink->pNamed->sName) : String_1400357E0());
    return pOut;
}
