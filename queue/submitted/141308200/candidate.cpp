// ezOptionParser (published source, MIT licence), rebuilt with its class.
#include <new>
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
struct IAllocator
{
    virtual ~IAllocator() {}
    virtual void* Allocate(size_t nSize, size_t nAlignment) = 0;
    virtual void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) = 0;
    virtual int Slot3() = 0;
    virtual void Free(void* pMemory) = 0;
    virtual size_t GetSize(void* pMemory) = 0;
};
struct DefaultAllocator : IAllocator
{
    void* Allocate(size_t nSize, size_t nAlignment) override;                     // 0x0000000140B42F80
    void* Reallocate(void* pMemory, size_t nSize, size_t nAlignment) override;    // 0x0000000140B42FD0
    int Slot3() override;                                                          // 0x0000000140078600
    void Free(void* pMemory) override;                                             // 0x0000000140B430B0
    size_t GetSize(void* pMemory) override;                                        // 0x0000000140B430C0
};
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
static IAllocator* g_pAllocator;              // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
        g_pAllocator = new (&g_DefaultAllocator) DefaultAllocator;
    return g_pAllocator;
}
void operator delete(void* pMemory, size_t nSize) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
void operator delete[](void* pMemory) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
#include <map>
#include <string>
#include <vector>
// The parts of the standard library that the game calls through shared copies.
template <> void std::_Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> __declspec(allocator) void* std::_Allocate<16, std::_Default_allocate_traits, 0>(const size_t nBytes);   // 0x0000000140752F30
class ezOptionValidator
{
public:
    enum OP { NOOP = 0 };
    enum TYPE { NOTYPE = 0, S1, U1, S2, U2, S4, U4, S8, U8, F, D, T };
    ~ezOptionValidator();
    void reset();

    union
    {
        char* s1;
        unsigned char* u1;
        short* s2;
        unsigned short* u2;
        int* s4;
        unsigned int* u4;
        long long* s8;
        unsigned long long* u8;
        float* f;
        double* d;
        std::string** t;
    };                                           // 0x00
    char op;                                     // 0x08
    char unk09[3];
    char type;                                   // 0x0C
    int size;                                    // 0x10
    bool insensitive;                            // 0x14
};

class OptionGroup
{
public:
    ~OptionGroup();   // 0x0000000141308390
    void clearArgs();

    std::string defaults;                        // 0x00
    char delim;                                  // 0x20
    int expectArgs;                              // 0x24
    std::string help;                            // 0x28
    char isRequired;                             // 0x48
    std::vector<std::string*> flags;             // 0x50
    char isSet;                                  // 0x68
    std::vector<std::vector<std::string*>*> args;   // 0x70
    std::vector<int> parseIndex;                 // 0x88
};

class ezOptionParser
{
public:
    ezOptionParser();
    ~ezOptionParser();
    void reset();   // 0x0000000141308910

    char doublespace;                            // 0x000
    std::string overview;                        // 0x008
    std::string syntax;                          // 0x028
    std::string example;                         // 0x048
    std::string footer;                          // 0x068
    std::map<std::string, int> optionGroupIds;   // 0x088
    std::vector<OptionGroup*> groups;            // 0x098
    std::vector<std::string*> unknownArgs;       // 0x0B0
    std::vector<std::string*> firstArgs;         // 0x0C8
    std::vector<std::string*> lastArgs;          // 0x0E0
    std::map<int, ezOptionValidator*> validators;   // 0x0F8
    std::map<int, int> groupMaps;                // 0x108
};

__forceinline void ezOptionValidator::reset()
{
#define CLEAR(TYPE, P) case TYPE: if (P) delete[] P; P = 0; break;
    switch (type)
    {
    CLEAR(S1, s1);
    CLEAR(U1, u1);
    CLEAR(S2, s2);
    CLEAR(U2, u2);
    CLEAR(S4, s4);
    CLEAR(U4, u4);
    CLEAR(S8, s8);
    CLEAR(U8, u8);
    CLEAR(F, f);
    CLEAR(D, d);
    case T:
        for (int i = 0; i < size; ++i)
            delete t[i];
        delete[] t;
        t = 0;
        break;
    default:
        break;
    }
    size = 0;
    op = NOOP;
    type = NOTYPE;
}

// 0x0000000141308200
ezOptionValidator::~ezOptionValidator()
{
    reset();
}
