import re,os
exec(open('/root/ftdl/jr.py').read().split("if __name__=='__main__'")[0])
def fnv(sig,J=J):
    m=re.search(r'\n(?:static )?(?:inline )?(?:bool|void|Reader::Char|Value &) *\n(?:Reader::)?'+re.escape(sig),J); i=m.start()+1; t=J[i:J.index('\n}\n',i)+3]
    h,b=t.split('{',1); return re.sub(r'\s+',' ',h).strip().replace('( ','(').replace(' )',')')+'\n{'+b
TOP='''#include <stack>
#include <utility>
template<> std::string& std::string::append(const char* pText, size_t nLength);   // 0x0000000140BC1380
template<> std::string& std::string::insert(size_t nOffset, const char* pText, size_t nLength);   // 0x0000000141442930
extern "C" void* memcpy(void* pDest, const void* pSrc, size_t nSize);   // 0x00000001415714E0
int sub_00000001400A3C50(const char* szBuffer, const char* szFormat, ...);   // 0x00000001400A3C50

enum ValueType
{
    nullValue = 0,
    intValue,
    uintValue,
    realValue,
    stringValue,
    booleanValue,
    arrayValue,
    objectValue
};

class JsonValue_14136C180
{
public:
%s    JsonValue_14136C180(const JsonValue_14136C180& other);   // 0x0000000141536730
    ~JsonValue_14136C180();   // 0x00000001415369E0

    JsonValue_14136C180& operator=(const JsonValue_14136C180& other)
    {
        JsonValue_14136C180 temp(other);
        swap(temp);
        return *this;
    }
    void swap(JsonValue_14136C180& other)
    {
        ValueType temp = type_;
        type_ = other.type_;
        other.type_ = temp;
        std::swap(value_, other.value_);
        int temp2 = allocated_;
        allocated_ = other.allocated_;
        other.allocated_ = temp2;
    }

private:
    union ValueHolder
    {
        int int_;
        unsigned int uint_;
        double real_;
        bool bool_;
        char* string_;
        void* map_;
    } value_;                  // 0x00
    ValueType type_ : 8;       // 0x08
    int allocated_ : 1;
    void* comments_;           // 0x10
};

'''
CT='    JsonValue_14136C180(%s value) : type_(%s), comments_(0) { value_.%s = value; }\n'
MEM='''    class Token
    {
    public:
        int type_;             // 0x00
        Location start_;       // 0x08
        Location end_;         // 0x10
    };
    bool addError(const std::string& message, Token& token, Location extra = 0);   // 0x00000001415352B0
%s    JsonValue_14136C180& currentValue() { return *(nodes_.top()); }

    std::stack<JsonValue_14136C180*> nodes_;   // 0x00'''
def make(va,name,ctors,mem,sig,pre=''):
    s=HD%(name,MEM%mem); s=s.replace('    class Token;\n\n    class Token\n','    class Token\n').replace('    class Token;\n','').replace('class Reader\n',TOP%ctors+'class Reader\n',1)
    s=s.replace('// JsonCpp 0.5.0 is in the public domain.','// JsonCpp 0.5.0 is in the public domain. Its value class is Json::Value; the name here is the one the other units use.')
    f=fnv(sig).replace('sscanf(','sub_00000001400A3C50(')
    f=re.sub(r'Value::UInt','UInt',f); f=re.sub(r'Value::Int\b','Int',f)
    d='/home/claude/iblis-2r/work/'+va; os.makedirs(d,exist_ok=True); open(d+'/candidate.cpp','w').write(s+pre+'// 0x%016X\n'%int(va,16)+f)
make('141534A50','decodeDouble',CT%('double','realValue','real_'),'    bool decodeDouble(Token& token);\n','decodeDouble(')
