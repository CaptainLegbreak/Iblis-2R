// ezOptionParser (published source, MIT licence), rebuilt with its class.
#include "D2R/Allocator.h"
#include <map>
#include <string>
#include <vector>
// The parts of the standard library that the game calls through shared copies.
template <> void std::_Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> __declspec(allocator) void* std::_Allocate<16, std::_Default_allocate_traits, 0>(const size_t nBytes);   // 0x0000000140752F30
//STRX
class ezOptionValidator
{
public:
    ~ezOptionValidator();   // 0x0000000141308200
    char aData[24];
};

class OptionGroup
{
public:
    ~OptionGroup();   // 0x0000000141308390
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

// 0x00000001413086A0
ezOptionParser::~ezOptionParser()
{
    reset();
}
