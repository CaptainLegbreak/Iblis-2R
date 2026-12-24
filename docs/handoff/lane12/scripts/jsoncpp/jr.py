import re,os
J=open('/tmp/jr.cpp',encoding='latin1').read()
HD='''// Json::Reader::%s from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
// with its class cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain.
// iblis: eh:sc

#include <string>
// The two parts of std::string that the game calls through shared copies.
template<> std::string& std::string::assign(const char* pText, size_t nLength);   // 0x0000000140752A90
template<> void std::_Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0

class Reader
{
public:
    typedef char Char;
    typedef const Char* Location;
    class Token;

%s
};

'''
def body(sig):
    m=re.search(r'\nbool *\nReader::'+re.escape(sig),J); i=m.start()+1; t=J[i:J.index('\n}\n',i)+3]
    h,b=t.split('{',1); return re.sub(r'\s+',' ',h).strip().replace('( ','(').replace(' )',')')+'\n{'+b
AE='    bool addError(const std::string& message, Token& token, Location extra = 0);   // 0x00000001414A6C70\n'
DU='    bool decodeUnicodeEscapeSequence(Token& token, Location& current, Location end, unsigned int& unicode);%s\n'
def put(va,n,mem,sig):
    d='/home/claude/iblis-2r/work/'+va; os.makedirs(d,exist_ok=True)
    open(d+'/candidate.cpp','w').write(HD%(n,mem.rstrip('\n'))+'// 0x%016X\n'%int(va,16)+body(sig))
if __name__=='__main__' or 1:
    put('1414A6B10','decodeUnicodeEscapeSequence',AE+DU%'','decodeUnicodeEscapeSequence(')
    put('1414A6980','decodeUnicodeCodePoint',AE+DU%'   // 0x00000001414A6B10'+'    bool decodeUnicodeCodePoint(Token& token, Location& current, Location end, unsigned int& unicode);\n','decodeUnicodeCodePoint(')
    RD='''    char unk0x00[0x70];        // the open values, the errors and the document's text
    Location begin_;           // 0x70
    Location end_;             // 0x78
    Location current_;         // 0x80
    Location lastValueEnd_;    // 0x88
    JsonValue_1412DD920* lastValue_;   // 0x90
    std::string commentsBefore_;       // 0x98
    bool features_[2];         // 0xB8
    bool collectComments_;     // 0xBA
'''
    def fnv(sig):
        m=re.search(r'\n(?:static )?(?:inline )?(?:bool|void|Reader::Char) *\n(?:Reader::)?'+re.escape(sig),J); i=m.start()+1; t=J[i:J.index('\n}\n',i)+3]
        h,b=t.split('{',1); return re.sub(r'\s+',' ',h).strip().replace('( ','(').replace(' )',')')+'\n{'+b
    d='/home/claude/iblis-2r/work/1414A5580'; os.makedirs(d,exist_ok=True)
    mem='''    bool readComment();
    bool readCStyleComment();
    bool readCppStyleComment();
    Char getNextChar();
    void addComment(Location begin, Location end, CommentPlacement placement);

'''+RD
    s=HD%('readComment',mem.rstrip('\n'))
    s=s.replace('class Reader\n','''template<> std::string& std::string::append(const char* pText, size_t nLength);   // 0x0000000140B47040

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
    void setComment(const std::string& comment, CommentPlacement placement);   // 0x00000001414A9190
};

#define assert(condition)

class Reader
''',1).replace('0x0000000140752A90\n','0x0000000140752A90\n',1)
    b=[fnv('containsNewLine(')]+['inline '+fnv(x).replace('Reader::Char Reader','Reader::Char Reader') for x in('getNextChar(','readCStyleComment(','readCppStyleComment(','addComment(')]
    open(d+'/candidate.cpp','w').write(s+'\n'.join(b)+'\n// 0x00000001414A5580\n'+fnv('readComment('))
    d='/home/claude/iblis-2r/work/1414A6700'; os.makedirs(d,exist_ok=True)
    s=HD%('decodeString','''    class Token
    {
    public:
        int type_;             // 0x00
        Location start_;       // 0x08
        Location end_;         // 0x10
    };
    bool addError(const std::string& message, Token& token, Location extra = 0);   // 0x00000001414A6C70
    bool decodeUnicodeCodePoint(Token& token, Location& current, Location end, unsigned int& unicode);   // 0x00000001414A6980
    bool decodeString(Token& token, std::string& decoded);''')
    s=s.replace('    class Token;\n\n    class Token\n','    class Token\n').replace('    class Token;\n','')
    s=s.replace('class Reader\n','''template<> std::string& std::string::append(const char* pText, size_t nLength);   // 0x0000000140B47040
template<> void std::string::reserve(size_t nCapacity);   // 0x00000001414A4650
template<> void std::string::push_back(char c);   // 0x0000000140753900
std::string sub_00000001414A4820(unsigned int cp);   // 0x00000001414A4820

class Reader
''',1)
    open(d+'/candidate.cpp','w').write(s+'// 0x00000001414A6700\n'+fnv('decodeString( Token &token, std').replace('codePointToUTF8','sub_00000001414A4820'))
