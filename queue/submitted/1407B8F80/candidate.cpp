typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

template <class T>
inline T&& Move_1407B8F80(T& tOther)
{
    return static_cast<T&&>(tOther);
}

struct String_140237810
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x40];                     // 0x18

    String_140237810(const String_140237810& tOther);   // 0x0000000140237810
    // iblis: differs its copy constructor; verified as a function taking the source as a string view
};

// A string copied by 0x14008DAA0, with a 256-byte buffer.
struct String_14008DAA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x100];                    // 0x18

    String_14008DAA0(const String_14008DAA0& tOther);   // 0x000000014008DAA0
    // iblis: differs its copy constructor; verified as a function taking the source as a string view
};

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
};

struct String_1407B9370
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x32];                         // 0x18

    String_1407B9370(String_1407B9370&& other);   // 0x00000001407B9370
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
            new (aStorage) T(Move_1407B8F80(*reinterpret_cast<T*>(other.aStorage)));
    }
    Optional_140C520F0(const Optional_140C520F0& other)
        : bEngaged(other.bEngaged)
    {
        if (bEngaged)
            new (aStorage) T(*reinterpret_cast<const T*>(other.aStorage));
    }
};

extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the C runtime prototype

struct Base_1407B8F80
{
    virtual void Slot0() = 0;
    virtual void Slot1();                   // 0x000000014005F410
    virtual void Destroy();                   // 0x0000000140658040

    bool b08;                               // 0x08
    String_140237810 t10;                   // 0x10
    String_14008DAA0 t68;                   // 0x68
    int n180;                               // 0x180
    Optional_140C520F0<int> t184;           // 0x184

    Base_1407B8F80(const Base_1407B8F80& tOther)
        : b08(tOther.b08), t10(tOther.t10), t68(tOther.t68), n180(tOther.n180), t184(tOther.t184)
    {
    }
};

struct Record_1407B8F80 : Base_1407B8F80
{
    virtual void Slot0();                   // 0x00000001407D64A0
    virtual void Destroy();                   // 0x00000001406580E0

    Inner_14051EDB0 t190;                                   // 0x190
    Optional_140C520F0<String_1407B9370> t1E8;              // 0x1E8
    unsigned long long n240;                                // 0x240
    Optional_140C520F0<unsigned long long> t248;            // 0x248

    Record_1407B8F80(Record_1407B8F80&& tOther);
};

// Move constructor; the base has only a copy constructor.
// 0x00000001407B8F80
Record_1407B8F80::Record_1407B8F80(Record_1407B8F80&& tOther)
    : Base_1407B8F80(tOther), t190(Move_1407B8F80(tOther.t190)), t1E8(Move_1407B8F80(tOther.t1E8)), n240(tOther.n240), t248(Move_1407B8F80(tOther.t248))
{
}
