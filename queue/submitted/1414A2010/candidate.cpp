// Json::valueToString( double ) from the published source of JsonCpp 0.5.0 (src/lib_json/json_writer.cpp). It is JsonCpp's own
// code, not a reconstruction. JsonCpp 0.5.0 is in the public domain.
// iblis: eh:sc

#include <stdio.h>
#include <string>
#include <string.h>

namespace std
{
template <> void _Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> string& string::assign(const char* pText, size_t nCount);   // 0x0000000140752A90
}

int sub_00000001413C0EA0(char* pBuffer, size_t nSize, const char* pFormat, ...);   // 0x00000001413C0EA0

// 0x00000001414A2010
std::string sub_00000001414A2010( double value )
{
   char buffer[32];
   sub_00000001413C0EA0(buffer, sizeof(buffer), "%#.16g", value); 
   char* ch = buffer + strlen(buffer) - 1;
   if (*ch != '0') return buffer; // nothing to truncate, so save time
   while(ch > buffer && *ch == '0'){
     --ch;
   }
   char* last_nonzero = ch;
   while(ch >= buffer){
     switch(*ch){
     case '0':
     case '1':
     case '2':
     case '3':
     case '4':
     case '5':
     case '6':
     case '7':
     case '8':
     case '9':
       --ch;
       continue;
     case '.':
       // Truncate zeroes to save bytes in output, but keep one.
       *(last_nonzero+2) = '\0';
       return buffer;
     default:
       return buffer;
     }
   }
   return buffer;
}
