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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The move assignment shared (folded) with the 16-character-buffer string: it only touches the pointer, size and
// capacity words and the first buffer bytes, which both layouts place alike.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct String_1407496C0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x32];                         // 0x18

    String_1407496C0(String_1407496C0&& other);   // 0x00000001407496C0

    void Assign(String_1407496C0& other)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(*reinterpret_cast<String_14007A040*>(&other));
    }
    ~String_1407496C0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Optional_140749500
{
    union
    {
        String_1407496C0 tValue;                // 0x00
    };
    bool bSet;                                  // 0x50

    void Reset()
    {
        if (bSet)
            tValue.~String_1407496C0();
        bSet = false;
    }
};

void sub_00000001407495A0(Optional_140749500* pLeft, Optional_140749500* pRight);   // 0x00000001407495A0

// From the verified 0x140B87920 unit (builds a string from a view).
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
struct StringView_0000000140B87920
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
String_1400357E0* sub_0000000140B87920(String_1400357E0* pString, const StringView_0000000140B87920* pView);   // 0x0000000140B87920

void sub_00000001400648B0(void* pOut, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
void sub_0000000140B8AB40(void* pThis, const void* pOther);   // 0x0000000140B8AB40

// The same optional string, with an empty constructor so a local copy can be made.
struct OptionalCopy_140B923C0
{
    alignas(8) char aStorage[0x50];             // 0x00, a String_1407496C0 when set
    bool bSet;                                  // 0x50

    String_1407496C0& Value() { return *reinterpret_cast<String_1407496C0*>(aStorage); }
    OptionalCopy_140B923C0() {}
    ~OptionalCopy_140B923C0()
    {
        // the string's destructor, written with the capacity word's sign (top bit set: storage not owned)
        struct Words { char* pData; unsigned long long nSize; long long nCapacity; };
        Words* pWords = reinterpret_cast<Words*>(aStorage);
        if (bSet && pWords->nCapacity >= 0)
        {
            char* pOld = pWords->pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Record_140B923C0
{
    String_1400357E0 tName;                 // 0x00
    Optional_140749500 tNote;               // 0x28
    void* p80;                              // 0x80
    char t88[1];                            // 0x88

    Record_140B923C0& operator=(const Record_140B923C0& tOther);
};

// Copy assignment: the name, the optional note (copy and swap), the pointer and the member at 0x88.
// 0x0000000140B923C0
Record_140B923C0& Record_140B923C0::operator=(const Record_140B923C0& tOther)
{
    sub_00000001400648B0(&tName, tOther.tName.pData, tOther.tName.nSize);
    {
        OptionalCopy_140B923C0 tCopy;
        tCopy.bSet = tOther.tNote.bSet;
        if (tCopy.bSet)
            sub_0000000140B87920(reinterpret_cast<String_1400357E0*>(tCopy.aStorage), reinterpret_cast<const StringView_0000000140B87920*>(&tOther.tNote.tValue));
        sub_00000001407495A0(reinterpret_cast<Optional_140749500*>(&tCopy), &tNote);
    }
    p80 = tOther.p80;
    sub_0000000140B8AB40(t88, tOther.t88);
    return *this;
}
