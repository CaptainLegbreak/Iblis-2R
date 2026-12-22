#include <new>
#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// The move assignment shared (folded) with the 16-character-buffer string: it only touches the pointer, size and
// capacity words and the first buffer bytes, which both layouts place alike.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct String_1407B9370
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x32];                         // 0x18

    String_1407B9370(String_1407B9370&& other);   // 0x00000001407B9370

    void Assign(String_1407B9370& other)
    {
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(*reinterpret_cast<String_140088E90*>(&other));
    }
    ~String_1407B9370()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Optional_1407B91B0
{
    union
    {
        String_1407B9370 tValue;                // 0x00
    };
    bool bSet;                                  // 0x50

    void Reset()
    {
        if (bSet)
            tValue.~String_1407B9370();
        bSet = false;
    }
};

void sub_00000001407B9250(Optional_1407B91B0* pLeft, Optional_1407B91B0* pRight);   // 0x00000001407B9250

// From the verified 0x140C02510 unit (builds a string from a view).
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
struct StringView_0000000140C02510
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
String_140035890* sub_0000000140C02510(String_140035890* pString, const StringView_0000000140C02510* pView);   // 0x0000000140C02510

void sub_0000000140069E00(void* pOut, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
void sub_0000000140C05930(void* pThis, const void* pOther);   // 0x0000000140C05930

// The same optional string, with an empty constructor so a local copy can be made.
struct OptionalCopy_140C0D090
{
    alignas(8) char aStorage[0x50];             // 0x00, a String_1407B9370 when set
    bool bSet;                                  // 0x50

    String_1407B9370& Value() { return *reinterpret_cast<String_1407B9370*>(aStorage); }
    OptionalCopy_140C0D090() {}
    ~OptionalCopy_140C0D090()
    {
        // the string's destructor, written with the capacity word's sign (top bit set: storage not owned)
        struct Words { char* pData; unsigned long long nSize; long long nCapacity; };
        Words* pWords = reinterpret_cast<Words*>(aStorage);
        if (bSet && pWords->nCapacity >= 0)
        {
            char* pOld = pWords->pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Record_140C0D090
{
    String_140035890 tName;                 // 0x00
    Optional_1407B91B0 tNote;               // 0x28
    void* p80;                              // 0x80
    char t88[1];                            // 0x88

    Record_140C0D090& operator=(const Record_140C0D090& tOther);
};

// Copy assignment: the name, the optional note (copy and swap), the pointer and the member at 0x88.
// 0x0000000140C0D090
Record_140C0D090& Record_140C0D090::operator=(const Record_140C0D090& tOther)
{
    sub_0000000140069E00(&tName, tOther.tName.pData, tOther.tName.nSize);
    {
        OptionalCopy_140C0D090 tCopy;
        tCopy.bSet = tOther.tNote.bSet;
        if (tCopy.bSet)
            sub_0000000140C02510(reinterpret_cast<String_140035890*>(tCopy.aStorage), reinterpret_cast<const StringView_0000000140C02510*>(&tOther.tNote.tValue));
        sub_00000001407B9250(reinterpret_cast<Optional_1407B91B0*>(&tCopy), &tNote);
    }
    p80 = tOther.p80;
    sub_0000000140C05930(t88, tOther.t88);
    return *this;
}
