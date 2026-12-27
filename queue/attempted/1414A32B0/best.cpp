// Json::StyledWriter::writeCommentAfterValueOnSameLine from the published source of JsonCpp 0.5.0 (src/lib_json/json_writer.cpp),
// with its classes cut down to what is used here and the members the compiler inlined kept beside it. It is JsonCpp's own
// code, not a reconstruction. JsonCpp 0.5.0 is in the public domain. Its classes are Json::Value and
// Json::StyledWriter; the names here are the ones the other units use.
// iblis: eh:sc

#include <string>

// non-original: noalias, the link saw that these string functions touch nothing but their string and text.
namespace std
{
template <> void _Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> __declspec(noalias) string& string::assign(const char* pText, size_t nCount);   // 0x0000000140752A90
template <> __declspec(noalias) string& string::append(const char* pText, size_t nCount);   // 0x0000000140B47040
template <> string& string::insert(size_t nOffset, const char* pText, size_t nCount);   // 0x00000001413B42F0
template <> __declspec(noalias) void string::reserve(size_t nCapacity);   // 0x00000001414A4650
template <> __declspec(noalias) void string::push_back(char c);   // 0x0000000140753900
}

enum CommentPlacement
{
    commentBefore = 0,
    commentAfterOnSameLine,
    commentAfter,
    numberOfCommentPlacement
};

class JsonValue_1412DD920
{
public:
    bool hasComment(CommentPlacement placement) const;
    std::string getComment(CommentPlacement placement) const;

private:
    struct CommentInfo
    {
        char* comment_;        // 0x00
    };

    void* value_;              // 0x00
    int type_ : 8;             // 0x08
    int allocated_ : 1;
    CommentInfo* comments_;    // 0x10
};

inline bool JsonValue_1412DD920::hasComment( CommentPlacement placement ) const
{
   return comments_ != 0  &&  comments_[placement].comment_ != 0;
}

inline std::string JsonValue_1412DD920::getComment( CommentPlacement placement ) const
{
   if ( hasComment(placement) )
      return comments_[placement].comment_;
   return "";
}

class StyledWriter_1414A3150
{
public:
    void writeCommentBeforeValue(const JsonValue_1412DD920& root);
    void writeCommentAfterValueOnSameLine(const JsonValue_1412DD920& root);

private:
    static std::string normalizeEOL(const std::string& text);

    char childValues_[0x20];       // 0x00
    std::string document_;         // 0x20
};

inline std::string StyledWriter_1414A3150::normalizeEOL( const std::string &text )
{
   std::string normalized;
   normalized.reserve( text.length() );
   const char *begin = text.c_str();
   const char *end = begin + text.length();
   const char *current = begin;
   while ( current != end )
   {
      char c = *current++;
      if ( c == '\r' ) // mac or dos EOL
      {
         if ( *current == '\n' ) // convert dos EOL
            ++current;
         normalized += '\n';
      }
      else // handle unix EOL & other char
         normalized += c;
   }
   return normalized;
}

// 0x00000001414A32B0
void StyledWriter_1414A3150::writeCommentAfterValueOnSameLine( const JsonValue_1412DD920 &root )
{
   if ( root.hasComment( commentAfterOnSameLine ) )
   {
      std::string line( std::move( normalizeEOL( root.getComment( commentAfterOnSameLine ) ).insert( 0, " " ) ) );
      document_ += line;
   }

   if ( root.hasComment( commentAfter ) )
   {
      document_ += "\n";
      document_ += normalizeEOL( root.getComment( commentAfter ) );
      document_ += "\n";
   }
}
