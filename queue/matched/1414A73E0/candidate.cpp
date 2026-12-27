// Json's operator>>(std::istream&, Value&) from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
// with its classes cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its value class is Json::Value; the name here is the one the other units use.
// iblis: eh:sc

#include <deque>
#include <istream>
#include <stack>
#include <string>

// The runtime's throw function, with C++ linkage in a namespace of its own: for an extern "C" function the compiler
// assumes that it does not throw, and the state table of the original says that this one does.
namespace Runtime
{
__declspec(noreturn) void _CxxThrowException(void* pObject, _ThrowInfo* pInfo);   // 0x00000001414E3518
}
extern _ThrowInfo g_0000000141897470;   // 0x0000000141897470

extern void* g_0000000141557A80[];   // 0x0000000141557A80
extern void* g_0000000141557B40[];   // 0x0000000141557B40

struct Tag_140B46BE0   // chooses the constructor that sets nothing
{
};
struct Exception_140B46BE0
{
    void** pVtbl;                           // 0x00
    __std_exception_data tData;             // 0x08

    Exception_140B46BE0(Tag_140B46BE0) {}
    __forceinline Exception_140B46BE0(const char* const pWhat)
        : pVtbl(g_0000000141557A80), tData()
    {
        __std_exception_data tInit = { pWhat, true };
        __std_exception_copy(&tInit, &tData);
    }
};

// std::runtime_error with its constructor from a string, which is out of line in the image. It is a method here,
// so that the message string lives until the throw, as in a real throw expression.
struct RuntimeError_140B46BE0 : Exception_140B46BE0
{
    RuntimeError_140B46BE0() : Exception_140B46BE0(Tag_140B46BE0()) {}
    __declspec(noinline) RuntimeError_140B46BE0* Construct(const std::string& tMessage);
};

// 0x0000000140B46BE0
RuntimeError_140B46BE0* RuntimeError_140B46BE0::Construct(const std::string& tMessage)
{
    new (static_cast<Exception_140B46BE0*>(this)) Exception_140B46BE0(tMessage.c_str());
    pVtbl = g_0000000141557B40;
    return this;
}

// The parts of the library that the game calls through shared copies.
template <> void std::_Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> void* std::_Allocate<16, std::_Default_allocate_traits, 0>(const size_t nBytes);   // 0x0000000140752F30
std::istream& sub_00000001414A7AE0(std::istream& tStream, std::string& tText);   // 0x00000001414A7AE0
// iblis: differs std::getline; called here with no third argument setup, whole-program optimization dropped it

class JsonValue_1412DD920;
void sub_00000001412DD190(std::deque<JsonValue_1412DD920*>* pDeque) noexcept;   // 0x00000001412DD190
template <> __forceinline std::deque<JsonValue_1412DD920*>::~deque() noexcept { sub_00000001412DD190(this); }

typedef const char* Location;
struct Token
{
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
struct Deque_1412DD230;
void sub_00000001412DD230(Deque_1412DD230* pDeque) noexcept;   // 0x00000001412DD230
template <> __forceinline void std::deque<ErrorInfo>::_Tidy() noexcept { sub_00000001412DD230(reinterpret_cast<Deque_1412DD230*>(this)); }

class Reader
{
public:
    Reader() : allowComments_(true), strictRoot_(false) {}
    std::string getFormatedErrorMessages() const;   // 0x00000001414A6E70
    bool parse(const std::string& document, JsonValue_1412DD920& root);   // 0x00000001414A4A80
    // iblis: differs called here with no setup of the last argument; whole-program optimization dropped it

    // The published overload parse(std::istream&, root, collectComments); inlined, so it has a name of its own here.
    bool parseStream(std::istream& sin, JsonValue_1412DD920& root)
    {
        std::string doc;
        sub_00000001414A7AE0(sin, doc);
        return parse(doc, root);
    }

private:
    typedef std::deque<ErrorInfo> Errors;

    std::stack<JsonValue_1412DD920*> nodes_;   // 0x00
    Errors errors_;                         // 0x28
    std::string document_;                  // 0x50
    Location begin_;                        // 0x70
    Location end_;                          // 0x78
    Location current_;                      // 0x80
    Location lastValueEnd_;                 // 0x88
    JsonValue_1412DD920* lastValue_;        // 0x90
    std::string commentsBefore_;            // 0x98
    bool allowComments_;                    // 0xB8, features_.allowComments_
    bool strictRoot_;                       // 0xB9, features_.strictRoot_
    bool collectComments_;                  // 0xBA
};

// 0x00000001414A73E0
std::istream& sub_00000001414A73E0(std::istream& sin, JsonValue_1412DD920& root)
{
    Reader reader;
    bool ok = reader.parseStream(sin, root);
    if (!ok)
    {
        // throw std::runtime_error(reader.getFormatedErrorMessages());
        RuntimeError_140B46BE0 tError;
        Runtime::_CxxThrowException((tError.Construct(reader.getFormatedErrorMessages()), &tError), &g_0000000141897470);
    }
    return sin;
}
