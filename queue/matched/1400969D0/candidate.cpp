// rapidjson 1.1 PrettyWriter::PrettyPrefix (prettywriter.h), with WriteIndent inlined.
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
    __forceinline void Reserve(size_t_rj count = 1) {
        if ((long long)(sizeof(T) * count) > (stackEnd_ - stackTop_))
            Expand<T>(count);
    }
    template<typename T>
    __forceinline T* PushUnsafe(size_t_rj count = 1) {
        T* ret = reinterpret_cast<T*>(stackTop_);
        stackTop_ = &stackTop_[sizeof(T) * count];
        return ret;
    }
    template<typename T>
    __forceinline T* Push(size_t_rj count = 1) {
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
    __forceinline void Put(Ch c) { *stack_.template Push<Ch>() = c; }
    Ch* Push(size_t_rj count) { return stack_.template Push<Ch>(count); }
    void Pop(size_t_rj count) { stack_.template Pop<Ch>(count); }
    internal::Stack<CrtAllocator> stack_;
};
inline void PutReserve(StringBuffer& stream, size_t_rj count) { stream.Reserve(count); }
inline void PutUnsafe(StringBuffer& stream, char c) { stream.PutUnsafe(c); }
inline void PutN(StringBuffer& stream, char c, size_t_rj n) { memset(stream.stack_.template Push<char>(n), c, n * sizeof(c)); }
} // namespace rapidjson

using namespace rapidjson;
enum Type_140096D40 { kNullType = 0, kFalseType, kTrueType, kObjectType, kArrayType, kStringType, kNumberType };
enum PrettyFormatOptions { kFormatDefault = 0, kFormatSingleLineArray = 1 };
struct PrettyWriter_1400969D0
{
    struct Level {
        size_t_rj valueCount;
        bool inArray;
    };
    StringBuffer* os_;                               // 0x00
    internal::Stack<CrtAllocator> level_stack_;      // 0x08
    int maxDecimalPlaces_;                           // 0x38
    bool hasRoot_;                                   // 0x3C
    char padBase3D[3];                               // end of the Writer base (sizeof 0x40)
    char indentChar_;                                // 0x40
    unsigned indentCharCount_;                       // 0x44
    PrettyFormatOptions formatOptions_;              // 0x48
    void PrettyPrefix(Type_140096D40 type);
    __forceinline void WriteIndent() {
        size_t_rj count = (level_stack_.GetSize() / sizeof(Level)) * indentCharCount_;
        PutN(*os_, static_cast<char>(indentChar_), count);
    }
};
// 0x00000001400969D0
void PrettyWriter_1400969D0::PrettyPrefix(Type_140096D40 type)
{
    (void)type;
    if (level_stack_.GetSize() != 0) { // this value is not at root
        Level* level = level_stack_.template Top<Level>();

        if (level->inArray) {
            if (level->valueCount > 0) {
                os_->Put(','); // add comma if it is not the first element in array
                if (formatOptions_ & kFormatSingleLineArray)
                    os_->Put(' ');
            }

            if (!(formatOptions_ & kFormatSingleLineArray)) {
                os_->Put('\n');
                WriteIndent();
            }
        }
        else {  // in object
            if (level->valueCount > 0) {
                if (level->valueCount % 2 == 0) {
                    os_->Put(',');
                    os_->Put('\n');
                }
                else {
                    os_->Put(':');
                    os_->Put(' ');
                }
            }
            else
                os_->Put('\n');

            if (level->valueCount % 2 == 0)
                WriteIndent();
        }
        level->valueCount++;
    }
    else {
        hasRoot_ = true;
    }
}
