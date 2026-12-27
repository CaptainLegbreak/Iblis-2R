// Json::StyledStreamWriter::writeCommentAfterValueOnSameLine from the published source of JsonCpp 0.5.0 (src/lib_json/json_writer.cpp),
// with its classes cut down to what is used here and the members the compiler inlined kept beside it. It is JsonCpp's own
// code, not a reconstruction. JsonCpp 0.5.0 is in the public domain. Its classes are Json::Value and
// Json::StyledStreamWriter; the names here are the ones the other units use.
// iblis: eh:sc

#include <ostream>
#include <string>

// The library's operator for a text stays out of line.
std::ostream& sub_00000001413B8920(std::ostream& tStream, const char* pText);   // 0x00000001413B8920

// non-original: noalias, the link saw that these string functions touch nothing but their string and text.
namespace std
{
template <> void _Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> __declspec(noalias) string& string::assign(const char* pText, size_t nCount);   // 0x0000000140752A90
template <> __declspec(noalias) string& string::append(const char* pText, size_t nCount);   // 0x0000000140B47040
template <> string& string::insert(size_t nOffset, const char* pText, size_t nCount);   // 0x00000001413B42F0
template <> __declspec(noalias) void string::reserve(size_t nCapacity);   // 0x00000001414A4650
template <> __declspec(noalias) void string::push_back(char c);   // 0x0000000140753900
template <> ostream& _Insert_string(ostream& tStream, const char* pText, size_t nCount);   // 0x00000001413B8C90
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

class StyledStreamWriter_1414A3B70
{
public:
    void writeCommentBeforeValue(const JsonValue_1412DD920& root);
    void writeCommentAfterValueOnSameLine(const JsonValue_1412DD920& root);

private:
    static std::string normalizeEOL(const std::string& text);

    char childValues_[0x18];       // 0x00
    std::ostream* document_;       // 0x18
};

inline std::string StyledStreamWriter_1414A3B70::normalizeEOL( const std::string &text )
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

// 0x00000001414A4170
void StyledStreamWriter_1414A3B70::writeCommentAfterValueOnSameLine( const JsonValue_1412DD920 &root )
{
   if ( root.hasComment( commentAfterOnSameLine ) )
   {
      std::ostream &document = *document_;   // non-original: the image reads document_ before it makes the text
      document << std::string( std::move( normalizeEOL( root.getComment( commentAfterOnSameLine ) ).insert( 0, " " ) ) );
   }

   if ( root.hasComment( commentAfter ) )
   {
      sub_00000001413B8920( *document_, "\n" );
      std::ostream &document = *document_;   // non-original: the image reads document_ before it makes the text
      document << normalizeEOL( root.getComment( commentAfter ) );
      sub_00000001413B8920( *document_, "\n" );
   }
}
