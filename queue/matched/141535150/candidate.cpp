// Json::Reader::decodeUnicodeEscapeSequence from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
// with its class cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain.
// iblis: eh:sc

#include <string>
// The two parts of std::string that the game calls through shared copies.
template<> std::string& std::string::assign(const char* pText, size_t nLength);   // 0x00000001407C3660
template<> void std::_Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x00000001407C3A90

class Reader
{
public:
    typedef char Char;
    typedef const Char* Location;
    class Token;

    bool addError(const std::string& message, Token& token, Location extra = 0);   // 0x00000001415352B0
    bool decodeUnicodeEscapeSequence(Token& token, Location& current, Location end, unsigned int& unicode);
};

// 0x0000000141535150
bool Reader::decodeUnicodeEscapeSequence(Token &token, Location &current, Location end, unsigned int &unicode)
{
   const Location extra = current;   // read before the message is made, as the game does
   if ( end - extra < 4 )
      return addError( "Bad unicode escape sequence in string: four digits expected.", token, extra );
   unicode = 0;
   for ( int index =0; index < 4; ++index )
   {
      Char c = *current++;
      unicode *= 16;
      if ( c >= '0'  &&  c <= '9' )
         unicode += c - '0';
      else if ( c >= 'a'  &&  c <= 'f' )
         unicode += c - 'a' + 10;
      else if ( c >= 'A'  &&  c <= 'F' )
         unicode += c - 'A' + 10;
      else
      {
         const Location extra = current;
         return addError( "Bad unicode escape sequence in string: hexadecimal digit expected.", token, extra );
      }
   }
   return true;
}
