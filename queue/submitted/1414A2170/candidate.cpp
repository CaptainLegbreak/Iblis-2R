// Json::valueToQuotedString from the published source of JsonCpp 0.5.0 (src/lib_json/json_writer.cpp). It is JsonCpp's own
// code, not a reconstruction. JsonCpp 0.5.0 is in the public domain.
// iblis: eh:sc

#include <cstring>
#include <iomanip>
#include <sstream>
#include <string>

// The stream's buffer, as the unit of its destructor (0x00000001412CC020) has it: the get and put areas are reached through
// pointers to the pointers and counts.
struct Object_1412CC270
{
    const void* pVtbl;                  // 0x00
    char aUnknown08[0x10];
    char** ppGetFirst;                  // 0x18
    char** ppPutFirst;                  // 0x20
    char aUnknown28[0x10];
    char** ppGetNext;                   // 0x38
    char** ppPutNext;                   // 0x40
    char aUnknown48[8];
    int* pGetCount;                     // 0x50
    int* pPutCount;                     // 0x58
    char aUnknown60[8];
    char* pSeekHigh;                    // 0x68
    unsigned nState;                    // 0x70
};

// The library's operator for a text and its three manipulators, hex, uppercase and setw, stay out of line.
std::ostream& sub_00000001413B8920(std::ostream& tStream, const char* pText);   // 0x00000001413B8920
// The runtime's strpbrk; the image treats the call as one that may throw, which an extern "C" function here is not.
namespace Runtime
{
const char* strpbrk(const char* pText, const char* pSet);   // 0x00000001414F85F0
}
std::ios_base& sub_00000001414A1DE0(std::ios_base& tStream);   // 0x00000001414A1DE0
// iblis: differs the library's stream types, as this unit calls it
std::ios_base& sub_00000001414A1E00(std::ios_base& tStream);   // 0x00000001414A1E00
// iblis: differs the library's stream types, as this unit calls it
std::_Smanip<std::streamsize> sub_0000000141517708(std::streamsize nWidth);   // 0x0000000141517708
// iblis: differs the library's stream types, as this unit calls it

namespace std
{
template <> void _Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> string& string::assign(const char* pText, size_t nCount);   // 0x0000000140752A90
template <> string& string::append(const char* pText, size_t nCount);   // 0x0000000140B47040
template <> void string::reserve(size_t nCapacity);   // 0x00000001414A4650
template <> ostream& ostream::operator<<(int nValue);   // 0x00000001413C10E0
template <> void string::push_back(char c);   // 0x0000000140753900
// The library's operator for a manipulator with an argument, which reads the function before the argument.
template <> __forceinline ostream& operator<<(ostream& tStream, const _Smanip<streamsize>& tManipulator)
{
    void (*const pFunction)(ios_base&, streamsize) = tManipulator._Pfun;
    pFunction(static_cast<ios_base&>(tStream), tManipulator._Manarg);
    return tStream;
}
}

namespace std
{
// non-original: std::stringbuf::str as a constructor of the string, which takes the buffer twice where the library's constructor
// takes two iterators. The library's own function returns the string, and the compiler adds a flag for it that the image lacks.
template <>
template <>
__forceinline string::basic_string(const Object_1412CC270* pBuffer, const Object_1412CC270*, const allocator<char>&)
    : _Mypair(_Zero_then_variadic_args_t{})
{
    const Object_1412CC270& tBuffer = *pBuffer;
    _Tidy_init();
    if (!(tBuffer.nState & 2) && *tBuffer.ppPutNext)
    {
        const char* const pBase = *tBuffer.ppPutFirst;
        assign(pBase, (*tBuffer.ppPutNext < tBuffer.pSeekHigh ? tBuffer.pSeekHigh : *tBuffer.ppPutNext) - pBase);
    }
    else if (!(tBuffer.nState & 4) && *tBuffer.ppGetNext)
    {
        const char* const pBase = *tBuffer.ppGetFirst;
        assign(pBase, *tBuffer.ppGetNext + *tBuffer.pGetCount - pBase);
    }
}
}

struct Ios_1412CB8A0
{
    const void* pVtbl;                      // 0x00
};
void sub_00000001412CC020(Object_1412CC270* pBuf) noexcept;   // 0x00000001412CC020
void sub_0000000141517038(Ios_1412CB8A0* pBase);   // 0x0000000141517038
// iblis: differs std::ios_base's destructor, here for the base as this unit has it
extern const char g_000000014170D078[];   // 0x000000014170D078
extern const char g_000000014170CE40[];   // 0x000000014170CE40
extern const char g_000000014170CC90[];   // 0x000000014170CC90

// std::ostringstream as the toolset lays it out, with its destructor as the unit of 0x00000001412CB8A0 has it.
class Stream_1412CB8A0
{
public:
    Stream_1412CB8A0();   // 0x00000001412CBA90
    // non-original: noexcept(false), as the image has a state change before the last call of the inlined destructor.
    ~Stream_1412CB8A0() noexcept(false);
    operator std::ostream&() { return *reinterpret_cast<std::ostream*>(this); }
    const Object_1412CC270& Buffer() const { return *reinterpret_cast<const Object_1412CC270*>(&aBuffer); }

private:
    __forceinline void SetBase(const void* pTheVtbl, int nOwnSize)
    {
        *reinterpret_cast<const void**>(reinterpret_cast<char*>(this) + pVbtable[1]) = pTheVtbl;
        *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + pVbtable[1] - 4) = pVbtable[1] - nOwnSize;
    }
    static __forceinline Stream_1412CB8A0* From(Ios_1412CB8A0* pBase) { return reinterpret_cast<Stream_1412CB8A0*>(reinterpret_cast<char*>(pBase) - 0x88); }

    const int* pVbtable;                    // 0x00
    void* aBuffer[0x10];                    // 0x08
    void* aBase[0x0C];                      // 0x88
};

// 0x00000001412CB8A0
inline Stream_1412CB8A0::~Stream_1412CB8A0() noexcept(false)
{
    Ios_1412CB8A0* const pBase = reinterpret_cast<Ios_1412CB8A0*>(reinterpret_cast<char*>(this) + 0x88);
    From(pBase)->SetBase(g_000000014170D078, 0x88);
    sub_00000001412CC020(reinterpret_cast<Object_1412CC270*>(reinterpret_cast<char*>(pBase) - 0x80));
    From(pBase)->SetBase(g_000000014170CE40, 0x10);
    pBase->pVtbl = g_000000014170CC90;
    sub_0000000141517038(pBase);
}

static bool isControlCharacter(char ch)
{
   return ch > 0 && ch <= 0x1F;
}

static bool containsControlCharacter( const char* str )
{
   while ( *str ) 
   {
      const char c = *str;   // non-original: read first; the published line has *(str++) in the call
      ++str;
      if ( isControlCharacter( c ) )
         return true;
   }
   return false;
}

// non-original: the plain case is written with append and move, because operator+ adds a flag that the image lacks.
// 0x00000001414A2170
std::string valueToQuotedString( const char *value )
{
   // Not sure how to handle unicode...
   if (Runtime::strpbrk(value, "\"\\\b\f\n\r\t") == NULL && !containsControlCharacter( value ))
      return std::string( std::move( std::string( std::move( std::string("\"").append( value ) ) ).append( "\"" ) ) );
   // We have to walk value and escape any special characters.
   // Appending to std::string is not efficient, but this should be rare.
   // (Note: forward slashes are *not* rare, but I am not escaping them.)
   {  // non-original block and size_t: the published function has neither
   size_t maxsize = strlen(value)*2 + 3; // allescaped+quotes+NULL
   std::string result;
   result.reserve(maxsize); // to avoid lots of mallocs
   result += "\"";
   for (const char* c=value; *c != 0; ++c)
   {
      switch(*c)
      {
         case '\"':
            result += "\\\"";
            break;
         case '\\':
            result += "\\\\";
            break;
         case '\b':
            result += "\\b";
            break;
         case '\f':
            result += "\\f";
            break;
         case '\n':
            result += "\\n";
            break;
         case '\r':
            result += "\\r";
            break;
         case '\t':
            result += "\\t";
            break;
         //case '/':
            // Even though \/ is considered a legal escape in JSON, a bare
            // slash is also legal, so I see no reason to escape it.
            // (I hope I am not misunderstanding something.
            // blep notes: actually escaping \/ may be useful in javascript to avoid </ 
            // sequence.
            // Should add a flag to allow this compatibility mode and prevent this 
            // sequence from occurring.
         default:
            if ( isControlCharacter( *c ) )
            {
               Stream_1412CB8A0 oss;
               sub_00000001413B8920( oss, "\\u" ) << sub_00000001414A1DE0 << sub_00000001414A1E00 << std::setfill('0') << sub_0000000141517708(4) << static_cast<int>(*c);
               result += std::string( &oss.Buffer(), &oss.Buffer() );
            }
            else
            {
               result += *c;
            }
            break;
      }
   }
   result += "\"";
   return result;
   }
}
