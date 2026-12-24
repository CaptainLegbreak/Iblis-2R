// Json::Value::~Value from the published source of JsonCpp 0.5.0 (src/lib_json/json_value.cpp),
// with its classes cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its class is Json::Value; the names here are the ones the other units use.
// iblis: eh:sc


struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory) noexcept;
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

// The game's operator new and delete, inlined everywhere by link-time code generation.
inline void* __cdecl operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
inline void* __cdecl operator new[](size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
inline void __cdecl operator delete(void* pMemory) noexcept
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

enum CommentPlacement
{
    commentBefore = 0,
    commentAfterOnSameLine,
    commentAfter,
    numberOfCommentPlacement
};

#define JSON_ASSERT_UNREACHABLE

struct Handler_1414A7F20
{
    virtual ~Handler_1414A7F20();
    virtual char* makeMemberName(const char* memberName);                      // 0x08
    virtual void releaseMemberName(char* memberName);                          // 0x10
    virtual char* duplicateStringValue(const char* value, unsigned int length = 0xFFFFFFFF);   // 0x18
    virtual void releaseStringValue(char* value);                              // 0x20
};
Handler_1414A7F20** sub_00000001414A7E10();   // 0x00000001414A7E10
inline Handler_1414A7F20* valueAllocator() { return *sub_00000001414A7E10(); }

struct Comment_1414A7EA0;
void sub_00000001414A7EA0(Comment_1414A7EA0* pThis, const char* pText);   // 0x00000001414A7EA0

struct Comment_1414A7EA0
{
    char* comment_;                    // 0x00

    Comment_1414A7EA0();   // 0x0000000140772850
    ~Comment_1414A7EA0();   // 0x00000001414A7E70
    void setComment(const char* text) { sub_00000001414A7EA0(this, text); }
};
typedef Comment_1414A7EA0 CommentInfo;

struct Node_1414A9490;
void sub_00000001414A9490(void* pTree, void* pAllocator, Node_1414A9490* pNode) noexcept;   // 0x00000001414A9490
void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes) noexcept;   // 0x0000000140752EC0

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

class JsonValue_1412DD920
{
public:
    ~JsonValue_1412DD920();   // 0x00000001414A83A0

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

// 0x00000001414A83A0
JsonValue_1412DD920::~JsonValue_1412DD920()
{
   switch (type_)
   {
   case nullValue:
   case intValue:
   case uintValue:
   case realValue:
   case booleanValue:
      break;
   case stringValue:
      if (allocated_)
         valueAllocator()->releaseStringValue(value_.string_);
      break;
   case arrayValue:
   case objectValue:
      delete value_.map_;
      break;
   default:
      JSON_ASSERT_UNREACHABLE;
   }

   if (comments_)
      delete[] comments_;
}
