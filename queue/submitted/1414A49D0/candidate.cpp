// Json::Reader::Reader from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
// with its classes cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its value class is Json::Value; the name here is the one the other units use.
// iblis: eh:sc

#include <deque>
#include <stack>
#include <string>

// The parts of the library that the game calls through shared copies.
template <> void* std::_Allocate<16, std::_Default_allocate_traits, 0>(const size_t nBytes);   // 0x0000000140752F30

class JsonValue_1412DD920;
// The reader's stack is destroyed through one shared copy of the container's destructor.
void sub_00000001412DD190(std::deque<JsonValue_1412DD920*>* pDeque) noexcept;   // 0x00000001412DD190
template <> __forceinline std::deque<JsonValue_1412DD920*>::~deque() noexcept { sub_00000001412DD190(this); }

class Features
{
public:
    Features() : allowComments_(true), strictRoot_(false) {}

    bool allowComments_;                    // 0x00
    bool strictRoot_;                       // 0x01
};

class Reader
{
public:
    typedef const char* Location;
    Reader();

private:
    class Token
    {
    public:
        int type_;                          // 0x00
        Location start_;                    // 0x08
        Location end_;                      // 0x10
    };
    class ErrorInfo
    {
    public:
        Token token_;                       // 0x00
        std::string message_;               // 0x18
        Location extra_;                    // 0x38
    };
    typedef std::deque<ErrorInfo> Errors;
    typedef std::stack<JsonValue_1412DD920*> Nodes;

    Nodes nodes_;                           // 0x00
    Errors errors_;                         // 0x28
    std::string document_;                  // 0x50
    Location begin_;                        // 0x70
    Location end_;                          // 0x78
    Location current_;                      // 0x80
    Location lastValueEnd_;                 // 0x88
    JsonValue_1412DD920* lastValue_;        // 0x90
    std::string commentsBefore_;            // 0x98
    Features features_;                     // 0xB8
    bool collectComments_;                  // 0xBA
};

// 0x00000001414A49D0
Reader::Reader()
   : features_( Features() )
{
}
