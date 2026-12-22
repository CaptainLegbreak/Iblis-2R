// 0x00000001404CD240  RapidJSON UTF8<char>::Encode<StackStream<char>> (encodings.h, reader.h)

#include <stddef.h>

namespace rapidjson {

class CrtAllocator;
typedef unsigned SizeType;

// iblis: differs LTCG dropped the count argument of Expand in this build of the reader
namespace internal {

template <typename Allocator>
class Stack {
public:
    template<typename T>
    void Reserve(size_t count = 1) {
        if (static_cast<ptrdiff_t>(sizeof(T) * count) > (stackEnd_ - stackTop_))
            Expand<T>();
    }

    template<typename T>
    T* Push(size_t count = 1) {
        Reserve<T>(count);
        return PushUnsafe<T>(count);
    }

    template<typename T>
    T* PushUnsafe(size_t count = 1) {
        T* ret = reinterpret_cast<T*>(stackTop_);
        stackTop_ += sizeof(T) * count;
        return ret;
    }

    template<typename T>
    void Expand();

    Allocator* allocator_;
    Allocator* ownAllocator_;
    char* stack_;
    char* stackTop_;
    char* stackEnd_;
    size_t initialCapacity_;
};

template <> template <> void Stack<CrtAllocator>::Expand<char>();   // 0x00000001404CD3B0

} // namespace internal

template<typename CharType>
class StackStream {
public:
    typedef CharType Ch;

    StackStream(internal::Stack<CrtAllocator>& stack) : stack_(stack), length_(0) {}
    __forceinline void Put(Ch c) {
        *stack_.template Push<Ch>() = c;
        ++length_;
    }

    internal::Stack<CrtAllocator>& stack_;
    SizeType length_;
};

template<typename CharType = char>
struct UTF8 {
    typedef CharType Ch;

    template<typename OutputStream>
    static void Encode(OutputStream& os, unsigned codepoint) {
        if (codepoint <= 0x7F)
            os.Put(static_cast<Ch>(codepoint & 0xFF));
        else if (codepoint <= 0x7FF) {
            os.Put(static_cast<Ch>(0xC0 | ((codepoint >> 6) & 0xFF)));
            os.Put(static_cast<Ch>(0x80 | ((codepoint & 0x3F))));
        }
        else if (codepoint <= 0xFFFF) {
            os.Put(static_cast<Ch>(0xE0 | ((codepoint >> 12) & 0xFF)));
            os.Put(static_cast<Ch>(0x80 | ((codepoint >> 6) & 0x3F)));
            os.Put(static_cast<Ch>(0x80 | (codepoint & 0x3F)));
        }
        else {
            os.Put(static_cast<Ch>(0xF0 | ((codepoint >> 18) & 0xFF)));
            os.Put(static_cast<Ch>(0x80 | ((codepoint >> 12) & 0x3F)));
            os.Put(static_cast<Ch>(0x80 | ((codepoint >> 6) & 0x3F)));
            os.Put(static_cast<Ch>(0x80 | (codepoint & 0x3F)));
        }
    }
};

} // namespace rapidjson

// 0x00000001404CD240
template void rapidjson::UTF8<char>::Encode(rapidjson::StackStream<char>& os, unsigned codepoint);
