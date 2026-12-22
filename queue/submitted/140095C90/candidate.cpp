// rapidjson 1.1 GenericValue::Accept<PrettyWriter<StringBuffer>> (document.h), with PrettyWriter's Null, Bool, Int, Uint,
// Int64, Uint64, Double, String, Key, StartObject, EndObject, StartArray and EndArray inlined (prettywriter.h,
// writer.h with the StringBuffer specializations of WriteInt/WriteUint/WriteInt64/WriteUint64, itoa.h).
extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
// rapidjson 1.1 Writer<GenericStringBuffer<UTF8<>, CrtAllocator>> pieces: the output stack and its unsafe puts.
typedef unsigned long long size_t_rj;
typedef unsigned int SizeType;
namespace rapidjson {
class CrtAllocator;
namespace internal {
template <typename Allocator>
class Stack {
public:
    template<typename T>
    void Expand(size_t_rj count);   // 0x0000000140097640
    template<typename T>
    void Reserve(size_t_rj count = 1) {
        if ((long long)(sizeof(T) * count) > (stackEnd_ - stackTop_))
            Expand<T>(count);
    }
    template<typename T>
    T* PushUnsafe(size_t_rj count = 1) {
        T* ret = reinterpret_cast<T*>(stackTop_);
        stackTop_ = &stackTop_[sizeof(T) * count];
        return ret;
    }
    template<typename T>
    T* Push(size_t_rj count = 1) {
        Reserve<T>(count);
        return PushUnsafe<T>(count);
    }
    template<typename T>
    T* Pop(size_t_rj count) {
        stackTop_ -= count * sizeof(T);
        return reinterpret_cast<T*>(stackTop_);
    }
    bool Empty() const { return stackTop_ == stack_; }
    template<typename T>
    T* Top() { return reinterpret_cast<T*>(stackTop_ - sizeof(T)); }
    size_t_rj GetSize() const { return static_cast<size_t_rj>(stackTop_ - stack_); }
    Allocator* allocator_;
    Allocator* ownAllocator_;
    char* stack_;
    char* stackTop_;
    char* stackEnd_;
    size_t_rj initialCapacity_;
};
} // namespace internal
struct StringBuffer {
    typedef char Ch;
    void Reserve(size_t_rj count) { stack_.template Reserve<Ch>(count); }
    void PutUnsafe(Ch c) { *stack_.template PushUnsafe<Ch>() = c; }
    void Put(Ch c) { *stack_.template Push<Ch>() = c; }
    Ch* Push(size_t_rj count) { return stack_.template Push<Ch>(count); }
    void Pop(size_t_rj count) { stack_.template Pop<Ch>(count); }
    internal::Stack<CrtAllocator> stack_;
};
inline void PutReserve(StringBuffer& stream, size_t_rj count) { stream.Reserve(count); }
inline void PutUnsafe(StringBuffer& stream, char c) { stream.PutUnsafe(c); }
inline void PutN(StringBuffer& stream, char c, size_t_rj n) { memset(stream.stack_.template Push<char>(n), c, n * sizeof(c)); }
} // namespace rapidjson

using namespace rapidjson;
enum Type_140095C90 { kNullType = 0, kFalseType = 1, kTrueType = 2, kObjectType = 3, kArrayType = 4, kStringType = 5, kNumberType = 6 };
enum PrettyFormatOptions_140095C90 { kFormatDefault = 0, kFormatSingleLineArray = 1 };

char* sub_0000000140091050(unsigned int nValue, char* pBuffer);   // 0x0000000140091050
char* sub_00000001400912C0(unsigned long long nValue, char* pBuffer);   // 0x00000001400912C0

namespace internal_140095C90 {
inline char* u32toa(unsigned int value, char* buffer) { return sub_0000000140091050(value, buffer); }
inline char* u64toa(unsigned long long value, char* buffer) { return sub_00000001400912C0(value, buffer); }
inline char* i32toa(int value, char* buffer) {
    unsigned int u = static_cast<unsigned int>(value);
    if (value < 0) {
        *buffer++ = '-';
        u = ~u + 1;
    }
    return u32toa(u, buffer);
}
inline char* i64toa(long long value, char* buffer) {
    unsigned long long u = static_cast<unsigned long long>(value);
    if (value < 0) {
        *buffer++ = '-';
        u = ~u + 1;
    }
    return u64toa(u, buffer);
}
}

// internal::Stack<CrtAllocator> as the writer's level stack: the same class, spelled apart here only so that its
// Expand<Level> instance (0x140097AA0) and the output's Expand<char> (0x140097640) get their own markers.
struct LevelStack_140095C90
{
    // Stack<CrtAllocator>::Expand<Level>
    void ExpandLevels(size_t_rj count);   // 0x0000000140097AA0
    template<typename T>
    void Reserve(size_t_rj count = 1) {
        if ((long long)(sizeof(T) * count) > (stackEnd_ - stackTop_))
            ExpandLevels(count);
    }
    template<typename T>
    T* Push(size_t_rj count = 1) {
        Reserve<T>(count);
        T* ret = reinterpret_cast<T*>(stackTop_);
        stackTop_ += sizeof(T) * count;
        return ret;
    }
    template<typename T>
    T* Pop(size_t_rj count) {
        stackTop_ -= count * sizeof(T);
        return reinterpret_cast<T*>(stackTop_);
    }
    size_t_rj GetSize() const { return static_cast<size_t_rj>(stackTop_ - stack_); }
    CrtAllocator* allocator_;
    CrtAllocator* ownAllocator_;
    char* stack_;
    char* stackTop_;
    char* stackEnd_;
    size_t_rj initialCapacity_;
};

struct PrettyWriter_140095C90
{
    struct Level {
        size_t_rj valueCount;
        bool inArray;
    };
    StringBuffer* os_;                               // 0x00
    LevelStack_140095C90 level_stack_;               // 0x08
    int maxDecimalPlaces_;                           // 0x38
    bool hasRoot_;                                   // 0x3C
    char padBase3D[3];                               // end of the Writer base (sizeof 0x40)
    char indentChar_;                                // 0x40
    unsigned indentCharCount_;                       // 0x44
    PrettyFormatOptions_140095C90 formatOptions_;    // 0x48

    // LTCG dropped the unused Type argument at every call
    void PrettyPrefix();                             // 0x00000001400969D0
    bool WriteBool(bool b);                          // 0x0000000140096D40
    bool WriteString(const char* str, SizeType length);   // 0x0000000140096BF0
    bool WriteDouble(double d);                      // 0x0000000140092100

    __forceinline bool WriteNull() {
        PutReserve(*os_, 4);
        PutUnsafe(*os_, 'n'); PutUnsafe(*os_, 'u'); PutUnsafe(*os_, 'l'); PutUnsafe(*os_, 'l'); return true;
    }
    __forceinline bool WriteInt(int i) {
        char* buffer = os_->Push(11);
        const char* end = internal_140095C90::i32toa(i, buffer);
        os_->Pop(static_cast<size_t_rj>(11 - (end - buffer)));
        return true;
    }
    __forceinline bool WriteUint(unsigned u) {
        char* buffer = os_->Push(10);
        const char* end = internal_140095C90::u32toa(u, buffer);
        os_->Pop(static_cast<size_t_rj>(10 - (end - buffer)));
        return true;
    }
    __forceinline bool WriteInt64(long long i64) {
        char* buffer = os_->Push(21);
        const char* end = internal_140095C90::i64toa(i64, buffer);
        os_->Pop(static_cast<size_t_rj>(21 - (end - buffer)));
        return true;
    }
    __forceinline bool WriteUint64(unsigned long long u64) {
        char* buffer = os_->Push(20);
        const char* end = internal_140095C90::u64toa(u64, buffer);
        os_->Pop(static_cast<size_t_rj>(20 - (end - buffer)));
        return true;
    }
    bool WriteStartObject() { os_->Put('{'); return true; }
    bool WriteEndObject()   { os_->Put('}'); return true; }
    bool WriteStartArray()  { os_->Put('['); return true; }
    bool WriteEndArray()    { os_->Put(']'); return true; }

    __forceinline bool Null()                 { PrettyPrefix();   return WriteNull(); }
    __forceinline bool Bool(bool b)           { PrettyPrefix(); return WriteBool(b); }
    __forceinline bool Int(int i)             { PrettyPrefix(); return WriteInt(i); }
    __forceinline bool Uint(unsigned u)       { PrettyPrefix(); return WriteUint(u); }
    __forceinline bool Int64(long long i64)   { PrettyPrefix(); return WriteInt64(i64); }
    __forceinline bool Uint64(unsigned long long u64) { PrettyPrefix(); return WriteUint64(u64); }
    __forceinline bool Double(double d)       { PrettyPrefix(); return WriteDouble(d); }
    __forceinline bool String(const char* str, SizeType length, bool copy = false) {
        (void)copy;
        PrettyPrefix();
        return WriteString(str, length);
    }
    __forceinline bool Key(const char* str, SizeType length, bool copy = false) { return String(str, length, copy); }

    __forceinline void WriteIndent() {
        size_t_rj count = (level_stack_.GetSize() / sizeof(Level)) * indentCharCount_;
        PutN(*os_, static_cast<char>(indentChar_), count);
    }
    __forceinline bool StartObject() {
        PrettyPrefix();
        Level* level = level_stack_.template Push<Level>();
        level->valueCount = 0;
        level->inArray = false;
        return WriteStartObject();
    }
    __forceinline bool EndObject(SizeType memberCount = 0) {
        (void)memberCount;
        bool empty = level_stack_.template Pop<Level>(1)->valueCount == 0;
        if (!empty) {
            os_->Put('\n');
            WriteIndent();
        }
        bool ret = WriteEndObject();
        (void)ret;
        return true;
    }
    __forceinline bool StartArray() {
        PrettyPrefix();
        Level* level = level_stack_.template Push<Level>();
        level->valueCount = 0;
        level->inArray = true;
        return WriteStartArray();
    }
    __forceinline bool EndArray(SizeType memberCount = 0) {
        (void)memberCount;
        bool empty = level_stack_.template Pop<Level>(1)->valueCount == 0;
        if (!empty && !(formatOptions_ & kFormatSingleLineArray)) {
            os_->Put('\n');
            WriteIndent();
        }
        bool ret = WriteEndArray();
        (void)ret;
        return true;
    }
};


#define RAPIDJSON_GETPOINTER(type, p) reinterpret_cast<type*>(reinterpret_cast<unsigned long long>(p) & 0x0000FFFFFFFFFFFFull)

struct GenericMember_140095C90;
// rapidjson's GenericMemberIterator<true, ...>: a wrapped member pointer
struct ConstMemberIterator_140095C90
{
    ConstMemberIterator_140095C90() : ptr_() {}
    explicit ConstMemberIterator_140095C90(const GenericMember_140095C90* p) : ptr_(p) {}
    ConstMemberIterator_140095C90& operator++();
    bool operator!=(ConstMemberIterator_140095C90 that) const { return ptr_ != that.ptr_; }
    const GenericMember_140095C90* operator->() const { return ptr_; }
    const GenericMember_140095C90* ptr_;
};
struct GenericValue_140095C90
{
    enum {
        kBoolFlag       = 0x0008,
        kNumberFlag     = 0x0010,
        kIntFlag        = 0x0020,
        kUintFlag       = 0x0040,
        kInt64Flag      = 0x0080,
        kUint64Flag     = 0x0100,
        kDoubleFlag     = 0x0200,
        kStringFlag     = 0x0400,
        kCopyFlag       = 0x0800,
        kInlineStrFlag  = 0x1000,
        kTypeMask = 0x07
    };
    struct Flag { char payload[14]; unsigned short flags; };
    struct String { SizeType length; SizeType hashcode; const char* str; };
    struct ShortString {
        enum { MaxChars = 14, MaxSize = MaxChars - 1, LenPos = MaxSize };
        char str[MaxChars];
        SizeType GetLength() const { return static_cast<SizeType>(MaxSize - str[LenPos]); }
    };
    union Number { struct I { int i; char padding[4]; } i; struct U { unsigned u; char padding2[4]; } u; long long i64; unsigned long long u64; double d; };
    struct ObjectData { SizeType size; SizeType capacity; GenericMember_140095C90* members; };
    struct ArrayData { SizeType size; SizeType capacity; GenericValue_140095C90* elements; };
    union Data { String s; ShortString ss; Number n; ObjectData o; ArrayData a; Flag f; };
    Data data_;

    Type_140095C90 GetType() const { return static_cast<Type_140095C90>(data_.f.flags & kTypeMask); }
    bool IsDouble() const { return (data_.f.flags & kDoubleFlag) != 0; }
    bool IsInt()    const { return (data_.f.flags & kIntFlag) != 0; }
    bool IsUint()   const { return (data_.f.flags & kUintFlag) != 0; }
    bool IsInt64()  const { return (data_.f.flags & kInt64Flag) != 0; }
    const char* GetString() const { return (data_.f.flags & kInlineStrFlag) ? data_.ss.str : RAPIDJSON_GETPOINTER(const char, data_.s.str); }
    SizeType GetStringLength() const { return ((data_.f.flags & kInlineStrFlag) ? (data_.ss.GetLength()) : data_.s.length); }
    GenericMember_140095C90* GetMembersPointer() const { return RAPIDJSON_GETPOINTER(GenericMember_140095C90, data_.o.members); }
    GenericValue_140095C90* GetElementsPointer() const { return RAPIDJSON_GETPOINTER(GenericValue_140095C90, data_.a.elements); }
    ConstMemberIterator_140095C90 MemberBegin() const { return ConstMemberIterator_140095C90(GetMembersPointer()); }
    ConstMemberIterator_140095C90 MemberEnd() const;
    const GenericValue_140095C90* Begin() const { return GetElementsPointer(); }
    const GenericValue_140095C90* End() const { return GetElementsPointer() + data_.a.size; }

    bool Accept(PrettyWriter_140095C90& handler) const;
};
struct GenericMember_140095C90
{
    GenericValue_140095C90 name;
    GenericValue_140095C90 value;
};

inline ConstMemberIterator_140095C90& ConstMemberIterator_140095C90::operator++() { ++ptr_; return *this; }
inline ConstMemberIterator_140095C90 GenericValue_140095C90::MemberEnd() const { return ConstMemberIterator_140095C90(GetMembersPointer() + data_.o.size); }

// 0x0000000140095C90
bool GenericValue_140095C90::Accept(PrettyWriter_140095C90& handler) const
{
    switch(GetType()) {
        case kNullType:     return handler.Null();
        case kFalseType:    return handler.Bool(false);
        case kTrueType:     return handler.Bool(true);

        case kObjectType:
            if (!handler.StartObject())
                return false;
            for (ConstMemberIterator_140095C90 m = MemberBegin(); m != MemberEnd(); ++m) {
                if (!handler.Key(m->name.GetString(), m->name.GetStringLength(), (m->name.data_.f.flags & kCopyFlag) != 0))
                    return false;
                if (!m->value.Accept(handler))
                    return false;
            }
            return handler.EndObject(data_.o.size);

        case kArrayType:
            if (!handler.StartArray())
                return false;
            for (const GenericValue_140095C90* v = Begin(); v != End(); ++v)
                if (!v->Accept(handler))
                    return false;
            return handler.EndArray(data_.a.size);

        case kStringType:
            return handler.String(GetString(), GetStringLength(), (data_.f.flags & kCopyFlag) != 0);

        default:
            if (IsDouble())         return handler.Double(data_.n.d);
            else if (IsInt())       return handler.Int(data_.n.i.i);
            else if (IsUint())      return handler.Uint(data_.n.u.u);
            else if (IsInt64())     return handler.Int64(data_.n.i64);
            else                    return handler.Uint64(data_.n.u64);
    }
}
