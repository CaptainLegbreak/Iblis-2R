typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

template <class T>
inline T&& Move_1407492D0(T& tOther)
{
    return static_cast<T&&>(tOther);
}

struct String_1401F2B60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x40];                     // 0x18

    String_1401F2B60(const String_1401F2B60& tOther);   // 0x00000001401F2B60
    // iblis: differs its copy constructor; verified as a function taking the source as a string view
};

// A string copied by 0x14007E3B0, with a 256-byte buffer.
struct String_14007E3B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x100];                    // 0x18

    String_14007E3B0(const String_14007E3B0& tOther);   // 0x000000014007E3B0
    // iblis: differs its copy constructor; verified as a function taking the source as a string view
};

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
};

struct String_1407496C0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x32];                         // 0x18

    String_1407496C0(String_1407496C0&& other);   // 0x00000001407496C0
};

// An optional value: storage, then the flag that says it holds one.
template <class T>
struct Optional_140BD6CB0
{
    alignas(T) char aStorage[sizeof(T)];
    bool bEngaged;

    Optional_140BD6CB0(Optional_140BD6CB0&& other)
        : bEngaged(other.bEngaged)
    {
        if (bEngaged)
            new (aStorage) T(Move_1407492D0(*reinterpret_cast<T*>(other.aStorage)));
    }
    Optional_140BD6CB0(const Optional_140BD6CB0& other)
        : bEngaged(other.bEngaged)
    {
        if (bEngaged)
            new (aStorage) T(*reinterpret_cast<const T*>(other.aStorage));
    }
};

extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the C runtime prototype

struct Base_1407492D0
{
    virtual void Slot0() = 0;
    virtual void Slot1();                   // 0x0000000140063C80
    virtual void Destroy();                   // 0x00000001405E8700

    bool b08;                               // 0x08
    String_1401F2B60 t10;                   // 0x10
    String_14007E3B0 t68;                   // 0x68
    int n180;                               // 0x180
    Optional_140BD6CB0<int> t184;           // 0x184

    Base_1407492D0(const Base_1407492D0& tOther)
        : b08(tOther.b08), t10(tOther.t10), t68(tOther.t68), n180(tOther.n180), t184(tOther.t184)
    {
    }
};

struct Record_1407492D0 : Base_1407492D0
{
    virtual void Slot0();                   // 0x0000000140765380
    virtual void Destroy();                   // 0x00000001405E87A0

    Inner_1404B0A80 t190;                                   // 0x190
    Optional_140BD6CB0<String_1407496C0> t1E8;              // 0x1E8
    unsigned long long n240;                                // 0x240
    Optional_140BD6CB0<unsigned long long> t248;            // 0x248

    Record_1407492D0(Record_1407492D0&& tOther);
};

// Move constructor; the base has only a copy constructor.
// 0x00000001407492D0
Record_1407492D0::Record_1407492D0(Record_1407492D0&& tOther)
    : Base_1407492D0(tOther), t190(Move_1407492D0(tOther.t190)), t1E8(Move_1407492D0(tOther.t1E8)), n240(tOther.n240), t248(Move_1407492D0(tOther.t248))
{
}
