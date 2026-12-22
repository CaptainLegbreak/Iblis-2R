// rapidjson 1.1 Writer::WriteBool (writer.h).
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
struct Writer_140096D40
{
    StringBuffer* os_;
    bool WriteBool(bool b);
};
// 0x0000000140096D40
bool Writer_140096D40::WriteBool(bool b)
{
    if (b) {
        PutReserve(*os_, 4);
        PutUnsafe(*os_, 't'); PutUnsafe(*os_, 'r'); PutUnsafe(*os_, 'u'); PutUnsafe(*os_, 'e');
    }
    else {
        PutReserve(*os_, 5);
        PutUnsafe(*os_, 'f'); PutUnsafe(*os_, 'a'); PutUnsafe(*os_, 'l'); PutUnsafe(*os_, 's'); PutUnsafe(*os_, 'e');
    }
    return true;
}
