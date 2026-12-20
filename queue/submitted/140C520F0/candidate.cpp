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

    Record_140C520F0(Record_140C520F0&& other);
};

// Move constructor, member by member.
// 0x0000000140C520F0
Record_140C520F0::Record_140C520F0(Record_140C520F0&& other)
    : n00(other.n00), n08(other.n08), tName(std::move(other.tName)), tLabel(std::move(other.tLabel)), nC0(other.nC0),
      nC8(other.nC8), nCC(other.nCC), nD0(other.nD0), tD8(std::move(other.tD8)), tValue(std::move(other.tValue)),
      n208(other.n208), n20C(other.n20C), t210(std::move(other.t210)), b218(other.b218)
{
}
