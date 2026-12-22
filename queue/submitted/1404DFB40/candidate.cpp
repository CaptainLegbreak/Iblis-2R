struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct EntryArray_1404D4D50;
void sub_00000001404D4D50(EntryArray_1404D4D50* pArray); // 0x00000001404D4D50
void sub_00000001404DF9F0(EntryArray_1404D4D50* pArray, EntryArray_1404D4D50* pOther); // 0x1404DF9F0

struct Array_1404DFB40
{
    char tStorage[0x18];
    Array_1404DFB40& operator=(Array_1404DFB40&& tOther)
    {
        if (this != &tOther) {
            sub_00000001404D4D50(reinterpret_cast<EntryArray_1404D4D50*>(this));
            sub_00000001404DF9F0(reinterpret_cast<EntryArray_1404D4D50*>(this), reinterpret_cast<EntryArray_1404D4D50*>(&tOther));
        }
        return *this;
    }
};

struct Inner_1404DFB40
{
    String_140088E90 tFirst;                // 0x00
    char unk0x28[0x30];
    String_140088E90 tSecond;               // 0x58
    char unk0x80[0x70];
    int nF0;                                // 0xF0
    unsigned long long qF8;                 // 0xF8
    unsigned long long q100;                // 0x100
    unsigned char b108;                     // 0x108
    unsigned char b109;                     // 0x109
    int n10C;                               // 0x10C
    Array_1404DFB40 tArray;                 // 0x110

    Inner_1404DFB40& operator=(Inner_1404DFB40&& tOther)
    {
        tFirst.MoveFrom(tOther.tFirst);
        tSecond.MoveFrom(tOther.tSecond);
        nF0 = tOther.nF0;
        qF8 = tOther.qF8;
        q100 = tOther.q100;
        b108 = tOther.b108;
        b109 = tOther.b109;
        n10C = tOther.n10C;
        tArray = static_cast<Array_1404DFB40&&>(tOther.tArray);
        return *this;
    }
};

struct Record_1404DFB40
{
    void* pVtable;                          // 0x00
    int n08;                                // 0x08
    unsigned long long q10;                 // 0x10
    unsigned long long q18;                 // 0x18
    unsigned long long q20;                 // 0x20
    int n28;                                // 0x28
    Inner_1404DFB40 tInner;                 // 0x30

    Record_1404DFB40& operator=(Record_1404DFB40&& tOther);
};

// 0x1404DFB40
Record_1404DFB40& Record_1404DFB40::operator=(Record_1404DFB40&& tOther)
{
    n08 = tOther.n08;
    q10 = tOther.q10;
    q18 = tOther.q18;
    q20 = tOther.q20;
    n28 = tOther.n28;
    tInner = static_cast<Inner_1404DFB40&&>(tOther.tInner);
    return *this;
}
