// Json::codePointToUTF8 from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp).
// It is JsonCpp's own code, not a reconstruction. JsonCpp 0.5.0 is in the public domain.
// std::string is spelled out below, since the game calls its append through one shared copy.
// iblis: eh:sc

struct String_1407C41F0;
String_1407C41F0* sub_00000001407C41F0(String_1407C41F0* pString, unsigned long long nCount, char c);   // 0x00000001407C41F0

struct String_1407C41F0
{
    union
    {
        char aBuffer[16];             // 0x00
        char* pData;
    };
    unsigned long long nSize;         // 0x10
    unsigned long long nRes;          // 0x18

    String_1407C41F0() noexcept
    {
        nSize = 0;
        nRes = 15;
        aBuffer[0] = 0;
    }
    ~String_1407C41F0();              // 0x00000001407C3540
    char* Ptr()
    {
        char* pResult = aBuffer;
        if (nRes >= 16)
            pResult = pData;
        return pResult;
    }
    char& operator[](unsigned long long n) { return Ptr()[n]; }
    void resize(unsigned long long n, char c = 0)
    {
        if (n <= nSize)
        {
            nSize = n;
            Ptr()[n] = 0;
        }
        else
            sub_00000001407C41F0(this, n - nSize, c);
    }
};

// 0x0000000141532E60
String_1407C41F0 sub_0000000141532E60(unsigned int cp)
{
   String_1407C41F0 result;
   
   // based on description from http://en.wikipedia.org/wiki/UTF-8

   if (cp <= 0x7f) 
   {
      result.resize(1);
      result[0] = static_cast<char>(cp);
   } 
   else if (cp <= 0x7FF) 
   {
      result.resize(2);
      result[1] = static_cast<char>(0x80 | (0x3f & cp));
      result[0] = static_cast<char>(0xC0 | (0x1f & (cp >> 6)));
   } 
   else if (cp <= 0xFFFF) 
   {
      result.resize(3);
      result[2] = static_cast<char>(0x80 | (0x3f & cp));
      result[1] = 0x80 | static_cast<char>((0x3f & (cp >> 6)));
      result[0] = 0xE0 | static_cast<char>((0xf & (cp >> 12)));
   }
   else if (cp <= 0x10FFFF) 
   {
      result.resize(4);
      result[3] = static_cast<char>(0x80 | (0x3f & cp));
      result[2] = static_cast<char>(0x80 | (0x3f & (cp >> 6)));
      result[1] = static_cast<char>(0x80 | (0x3f & (cp >> 12)));
      result[0] = static_cast<char>(0xF0 | (0x7 & (cp >> 18)));
   }

   return result;
}
