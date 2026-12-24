import re,os
J=open('/tmp/jv.cpp',encoding='latin1').read()
def fn(sig):
    i=J.index('\n'+sig)+1; return J[i:J.index('\n}\n',i)+3]
def noint(t): # drop the branches for the library's own containers, which the game leaves off
    o=[];st=[]
    for l in t.split('\n'):
        m=re.match(r'\s*#\s*(ifn?def)\s+JSON_VALUE_USE_INTERNAL_MAP',l)
        if m: st.append(m[1]=='ifndef'); continue
        if re.match(r'\s*#\s*else',l) and st: st[-1]=not st[-1]; continue
        if re.match(r'\s*#\s*endif',l) and st: st.pop(); continue
        if all(st): o.append(l)
    return '\n'.join(o)
HEAD='''// Json::Value::%s from the published source of JsonCpp 0.5.0 (src/lib_json/json_value.cpp),
// with its classes cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its class is Json::Value; the names here are the ones the other units use.
// iblis: eh:sc

%s
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// The game's operator new, inlined everywhere by link-time code generation.
inline void* __cdecl operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
inline void* __cdecl operator new[](size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
void __cdecl operator delete(void* pMemory) noexcept;   // 0x00000001405462D0
inline void __cdecl operator delete[](void* pMemory) noexcept { operator delete(pMemory); }

'''
ENUM='''enum ValueType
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

enum CommentPlacement
{
    commentBefore = 0,
    commentAfterOnSameLine,
    commentAfter,
    numberOfCommentPlacement
};

#define JSON_ASSERT_UNREACHABLE

'''
ALLOC='''struct Handler_1414A7F20
{
    virtual ~Handler_1414A7F20();
    virtual char* makeMemberName(const char* memberName);                      // 0x08
    virtual void releaseMemberName(char* memberName);                          // 0x10
    virtual char* duplicateStringValue(const char* value, unsigned int length = 0xFFFFFFFF);   // 0x18
    virtual void releaseStringValue(char* value);                              // 0x20
};
Handler_1414A7F20** sub_00000001414A7E10();   // 0x00000001414A7E10
inline Handler_1414A7F20* valueAllocator() { return *sub_00000001414A7E10(); }

'''
COMM='''struct Comment_1414A7EA0
{
    char* comment_;                    // 0x00

    Comment_1414A7EA0();   // 0x0000000140772850
    ~Comment_1414A7EA0();   // 0x00000001414A7E70
    void setComment(const char* text) { sub_00000001414A7EA0(this, text); }
};
typedef Comment_1414A7EA0 CommentInfo;

'''
CLS='''class JsonValue_1412DD920
{
public:
%s
private:
    union ValueHolder
    {
        int int_;
        unsigned int uint_;
        double real_;
        bool bool_;
        char* string_;
        ObjectValues* map_;
    } value_;                  // 0x00
    ValueType type_ : 8;       // 0x08
    int allocated_ : 1;
    CommentInfo* comments_;    // 0x10
};

'''
CZ='''class CZString
{
public:
    enum DuplicationPolicy
    {
        noDuplication = 0,
        duplicate,
        duplicateOnCopy
    };
    CZString(const CZString& other);   // 0x00000001414A7F20
    ~CZString();   // 0x00000001414A7F90
    bool operator<(const CZString& other) const
    {
        if (cstr_)
            return strcmp(cstr_, other.cstr_) < 0;
        return index_ < other.index_;
    }

    const char* cstr_;                 // 0x00
    int index_;                        // 0x08
};

class JsonValue_1412DD920;
typedef std::map<CZString, JsonValue_1412DD920> ObjectValues;

'''
def put(va,name,inc,parts,decl,body):
    d='/home/claude/iblis-2r/work/'+va; os.makedirs(d,exist_ok=True)
    body=re.sub(r'\bValue::Value\(','JsonValue_1412DD920::JsonValue_1412DD920(',body); body=body.replace('Value::~Value(','JsonValue_1412DD920::~JsonValue_1412DD920(').replace('Value::setComment','JsonValue_1412DD920::setComment')
    body=re.sub(r'\bconst Value\b','const JsonValue_1412DD920',body)
    h,b_=body.split('{',1); h=re.sub(r'\s+',' ',h).strip(); body=h+'\n{'+b_
    s=HEAD%(name,inc)+''.join(parts)+CLS%decl+'// 0x%016X\n'%int(va,16)+body.replace('( ','(').replace(' )',')')
    open(d+'/candidate.cpp','w').write(s)
COM2='''struct Comment_1414A7EA0;
void sub_00000001414A7EA0(Comment_1414A7EA0* pThis, const char* pText);   // 0x00000001414A7EA0

'''
put('1414A7FC0','Value(ValueType)','#include <cstring>\n#include <map>\n',[ENUM,CZ,'struct CommentInfo;\n\n'],'''    JsonValue_1412DD920(ValueType type);   // 0x00000001414A7FC0
    ~JsonValue_1412DD920();   // 0x00000001414A83A0
''',noint(fn('Value::Value( ValueType type )')))
put('1414A80F0','Value(const Value&)','#include <cstring>\n#include <map>\n',[ENUM,CZ,ALLOC,COM2,COMM],'''    JsonValue_1412DD920(const JsonValue_1412DD920& other);
    ~JsonValue_1412DD920();   // 0x00000001414A83A0
''',noint(fn('Value::Value( const Value &other )')))
put('1414A9190','setComment','#include <string>\n',[ENUM,ALLOC,COM2,COMM,'class ObjectValues;\n\n'],'''    __forceinline void setCommentText(const char* comment, CommentPlacement placement)
    {
        if (!comments_)
            comments_ = new CommentInfo[numberOfCommentPlacement];
        comments_[placement].setComment(comment);
    }
    void setComment(const std::string& comment, CommentPlacement placement);   // 0x00000001414A9190
''','void\n'+noint(fn('Value::setComment( const std::string')).replace('   setComment(','   setCommentText('))
MAP='''struct Node_1414A9490;
void sub_00000001414A9490(void* pTree, void* pAllocator, Node_1414A9490* pNode) noexcept;   // 0x00000001414A9490
void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

struct Node_1414A9490
{
    Node_1414A9490* pLeft;             // 0x00
    Node_1414A9490* pParent;           // 0x08
    Node_1414A9490* pRight;            // 0x10
    char unk0x18[0x30];
};

// std::map<CZString, Value>, whose clean-up the game calls through shared copies.
struct ObjectValues
{
    Node_1414A9490* pHead;             // 0x00
    unsigned long long nSize;          // 0x08

    ~ObjectValues()
    {
        sub_00000001414A9490(this, this, pHead->pParent);
        sub_0000000140752EC0(pHead, sizeof(Node_1414A9490));
    }
};

'''
put('1414A83A0','~Value','',[ENUM,ALLOC,COM2,COMM,MAP],'''    ~JsonValue_1412DD920();   // 0x00000001414A83A0
''',noint(fn('Value::~Value()')))
p='/home/claude/iblis-2r/work/1414A83A0/candidate.cpp'; s=open(p).read()
s=re.sub(r'void __cdecl operator delete\(void\* pMemory\) noexcept;[^\n]*\ninline void __cdecl operator delete\[\][^\n]*\n','''inline void __cdecl operator delete(void* pMemory) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
inline void __cdecl operator delete(void* pMemory, size_t) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
inline void __cdecl operator delete[](void* pMemory) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
inline void __cdecl operator delete[](void* pMemory, size_t) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
''',s).replace('operator new, inlined','operator new and delete, inlined'); open(p,'w').write(s)
