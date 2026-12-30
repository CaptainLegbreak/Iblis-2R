// iblis: std:c++17
// ezOptionParser (published source, MIT licence): splits a text at a delimiter.
#define _HAS_EXCEPTIONS 0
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
void* operator new(size_t nSize)
{
    void* pNew = GetAllocator()->Allocate(nSize, 16);
    if (!pNew)
        return nullptr;
    return pNew;
}
#include <map>
#include <string>
#include <vector>
// The parts of the standard library that the game calls through shared copies.
namespace std
{
[[noreturn]] void __cdecl _Xlength_error(const char* szMessage);   // 0x00000001414B8D88
[[noreturn]] void __cdecl _Xout_of_range(const char* szMessage);   // 0x00000001414B8DAC
extern _Prhand _Raise_handler;   // 0x0000000141C76418
// iblis: differs the standard library's own declaration in <exception>
template <> void _Deallocate<16>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> __declspec(allocator) void* _Allocate<16>(const size_t nBytes);   // 0x0000000140752F30
}
class ezOptionValidator
{
public:
    enum OP { NOOP = 0 };
    enum TYPE { NOTYPE = 0, S1, U1, S2, U2, S4, U4, S8, U8, F, D, T };
    ~ezOptionValidator();   // 0x0000000141308200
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

// 0x0000000141307FB0
void SplitDelim(const std::string& s, const char token, std::vector<std::string*>* result)
{
    std::string::const_iterator i = s.begin();
    std::string::const_iterator j = s.begin();
    const std::string::const_iterator e = s.end();
    while (i != e)
    {
        while (i != e && *i++ != token)
            ;
        std::string* newstr = new std::string(j, i);
        if (newstr->at(newstr->size() - 1) == token)
            newstr->erase(newstr->size() - 1);
        result->push_back(newstr);
        j = i;
    }
}
