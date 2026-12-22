// iblis: std:c++17
#include <new>
#include <utility>

struct String_1407B9370
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x32];                         // 0x18

    String_1407B9370(String_1407B9370&& other);   // 0x00000001407B9370
};

// A 0x118-byte value moved by 0x14008D9D0.
struct Value_14008D9D0
{
    unsigned long long a[0x118 / 8];

    Value_14008D9D0(Value_14008D9D0&& other);   // 0x000000014008D9D0
};

// An optional value: storage, then the flag that says it holds one.
template <class T>
struct Optional_140C520F0
{
    alignas(T) char aStorage[sizeof(T)];
    bool bEngaged;

    Optional_140C520F0(Optional_140C520F0&& other)
        : bEngaged(other.bEngaged)
    {
        if (bEngaged)
            new (aStorage) T(std::move(*reinterpret_cast<T*>(other.aStorage)));
    }
};

struct Record_140C520F0
{
    unsigned long long n00;                         // 0x00
    int n08;                                        // 0x08
    Optional_140C520F0<String_1407B9370> tName;     // 0x10
    Optional_140C520F0<String_1407B9370> tLabel;    // 0x68
    unsigned long long nC0;                         // 0xC0
    int nC8;                                        // 0xC8
    int nCC;                                        // 0xCC
    int nD0;                                        // 0xD0
    Optional_140C520F0<unsigned long long> tD8;     // 0xD8
    Optional_140C520F0<Value_14008D9D0> tValue;     // 0xE8
    int n208;                                       // 0x208
    int n20C;                                       // 0x20C
    Optional_140C520F0<int> t210;                   // 0x210
    bool b218;                                      // 0x218

    Record_140C520F0(Record_140C520F0&& other);   // 0x0000000140C520F0
    Record_140C520F0& operator=(Record_140C520F0&& other);   // 0x0000000140C52FB0
    ~Record_140C520F0();   // 0x0000000140C0B450
    // iblis: differs the record's destructor, which the registry has as a free function on the object
};


// An optional record: the record, then whether one is held.
struct OptionalRecord_140C51B70
{
    union
    {
        Record_140C520F0 tValue;
    };
    bool bEngaged;                                  // 0x220

    ~OptionalRecord_140C51B70() {}

    void Reset()
    {
        if (bEngaged)
            tValue.~Record_140C520F0();
        bEngaged = false;
    }
};

// Swaps two optional records: swaps the records when both hold one, otherwise moves the one held into the other.
// 0x0000000140C51B70
void sub_0000000140C51B70(OptionalRecord_140C51B70* pThis, OptionalRecord_140C51B70* pOther)
{
    if (pThis->bEngaged && pOther->bEngaged)
    {
        Record_140C520F0 tTemp(std::move(pThis->tValue));
        pThis->tValue = std::move(pOther->tValue);
        pOther->tValue = std::move(tTemp);
    }
    else if (pThis->bEngaged)
    {
        new (&pOther->tValue) Record_140C520F0(std::move(pThis->tValue));
        pOther->bEngaged = true;
        pThis->Reset();
    }
    else if (pOther->bEngaged)
    {
        new (&pThis->tValue) Record_140C520F0(std::move(pOther->tValue));
        pThis->bEngaged = true;
        pOther->Reset();
    }
}
