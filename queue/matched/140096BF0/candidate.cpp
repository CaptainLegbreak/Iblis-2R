// rapidjson 1.1 Writer::WriteString (writer.h), UTF8 to UTF8 without validation.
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
        stackTop_ += sizeof(T) * count;
        return ret;
    }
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
    internal::Stack<CrtAllocator> stack_;
};
inline void PutReserve(StringBuffer& stream, size_t_rj count) { stream.Reserve(count); }
inline void PutUnsafe(StringBuffer& stream, char c) { stream.PutUnsafe(c); }
} // namespace rapidjson

using namespace rapidjson;
struct StringStream_140096BF0
{
    const char* src_;
    const char* head_;
    explicit StringStream_140096BF0(const char* src) : src_(src), head_(src) {}
    char Peek() const { return *src_; }
    char Take() { return *src_++; }
    size_t_rj Tell() const { return static_cast<size_t_rj>(src_ - head_); }
};
struct Writer_140096BF0
{
    StringBuffer* os_;
    bool WriteString(const char* str, SizeType length);
};
// 0x0000000140096BF0
bool Writer_140096BF0::WriteString(const char* str, SizeType length)
{
    static const char hexDigits[16] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F' };
#define Z16 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
    static const char escape[256] = {
        'u', 'u', 'u', 'u', 'u', 'u', 'u', 'u', 'b', 't', 'n', 'u', 'f', 'r', 'u', 'u',
        'u', 'u', 'u', 'u', 'u', 'u', 'u', 'u', 'u', 'u', 'u', 'u', 'u', 'u', 'u', 'u',
          0,   0, '"',   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
        Z16, Z16,
          0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,'\\',   0,   0,   0,
        Z16, Z16, Z16, Z16, Z16, Z16, Z16, Z16, Z16, Z16
    };
#undef Z16
    PutReserve(*os_, 2 + length * 6);
    PutUnsafe(*os_, '\"');
    StringStream_140096BF0 is(str);
    while (is.Tell() < length) {
        const char c = is.Peek();
        if (escape[static_cast<unsigned char>(c)]) {
            is.Take();
            PutUnsafe(*os_, '\\');
            PutUnsafe(*os_, escape[static_cast<unsigned char>(c)]);
            if (escape[static_cast<unsigned char>(c)] == 'u') {
                PutUnsafe(*os_, '0');
                PutUnsafe(*os_, '0');
                PutUnsafe(*os_, hexDigits[static_cast<unsigned char>(c) >> 4]);
                PutUnsafe(*os_, hexDigits[static_cast<unsigned char>(c) & 0xF]);
            }
        }
        else
            PutUnsafe(*os_, is.Take());
    }
    PutUnsafe(*os_, '\"');
    return true;
}
