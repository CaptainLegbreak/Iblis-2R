// Json::Reader::readComment from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
// with its class cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain.
// iblis: eh:sc

#include <string>
// The two parts of std::string that the game calls through shared copies.
template<> std::string& std::string::assign(const char* pText, size_t nLength);   // 0x00000001407C3660
template<> void std::_Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x00000001407C3A90

template<> std::string& std::string::append(const char* pText, size_t nLength);   // 0x0000000140BC1380

enum CommentPlacement
{
    commentBefore = 0,
    commentAfterOnSameLine,
    commentAfter,
    numberOfCommentPlacement
};

class JsonValue_14136C180
{
public:
    void setComment(const std::string& comment, CommentPlacement placement);   // 0x00000001415377D0
};

#define assert(condition)

class Reader
{
public:
    typedef char Char;
    typedef const Char* Location;
    class Token;

    bool readComment();
    bool readCStyleComment();
    bool readCppStyleComment();
    Char getNextChar();
    void addComment(Location begin, Location end, CommentPlacement placement);

    char unk0x00[0x70];        // the open values, the errors and the document's text
    Location begin_;           // 0x70
    Location end_;             // 0x78
    Location current_;         // 0x80
    Location lastValueEnd_;    // 0x88
    JsonValue_14136C180* lastValue_;   // 0x90
    std::string commentsBefore_;       // 0x98
    bool features_[2];         // 0xB8
    bool collectComments_;     // 0xBA
};

static bool containsNewLine(Reader::Location begin, Reader::Location end)
{
   for ( ;begin < end; ++begin )
      if ( *begin == '\n'  ||  *begin == '\r' )
         return true;
   return false;
}

inline Reader::Char Reader::getNextChar()
{
   if ( current_ == end_ )
      return 0;
   return *current_++;
}

inline bool Reader::readCStyleComment()
{
   while ( current_ != end_ )
   {
      Char c = getNextChar();
      if ( c == '*'  &&  *current_ == '/' )
         break;
   }
   return getNextChar() == '/';
}

inline bool Reader::readCppStyleComment()
{
   while ( current_ != end_ )
   {
      Char c = getNextChar();
      if (  c == '\r'  ||  c == '\n' )
         break;
   }
   return true;
}

inline void Reader::addComment(Location begin, Location end, CommentPlacement placement)
{
   assert( collectComments_ );
   if ( placement == commentAfterOnSameLine )
   {
      assert( lastValue_ != 0 );
      JsonValue_14136C180* value = lastValue_;   // read before the text is made, as the game does
      value->setComment( std::string( begin, end ), placement );
   }
   else
   {
      if ( !commentsBefore_.empty() )
         commentsBefore_ += "\n";
      commentsBefore_ += std::string( begin, end );
   }
}

// 0x0000000141533BC0
bool Reader::readComment()
{
   Location commentBegin = current_ - 1;
   Char c = getNextChar();
   bool successful = false;
   if ( c == '*' )
      successful = readCStyleComment();
   else if ( c == '/' )
      successful = readCppStyleComment();
   if ( !successful )
      return false;

   if ( collectComments_ )
   {
      CommentPlacement placement = commentBefore;
      if ( lastValueEnd_  &&  !containsNewLine( lastValueEnd_, commentBegin ) )
      {
         if ( c != '*'  ||  !containsNewLine( commentBegin, current_ ) )
            placement = commentAfterOnSameLine;
      }

      addComment( commentBegin, current_, placement );
   }
   return true;
}
