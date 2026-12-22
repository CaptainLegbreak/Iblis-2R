// 0x0000000140092100  RapidJSON Writer<StringBuffer>::WriteDouble (writer.h), with internal::dtoa inlined

#include <stdint.h>
#include <stddef.h>

char* sub_0000000140091F40(char* buffer, int length, int k, int maxDecimalPlaces);   // 0x0000000140091F40
void sub_0000000140091CA0(double value, char* buffer, int* length, int* K);   // 0x0000000140091CA0

namespace rapidjson {

class CrtAllocator;

namespace internal {

class Double {
public:
    Double(double d) : d_(d) {}
    bool Sign() const { return (u_ & kSignMask) != 0; }
    bool IsNanOrInf() const { return (u_ & kExponentMask) == kExponentMask; }
    bool IsZero() const { return (u_ & (kExponentMask | kSignificandMask)) == 0; }

private:
    static const uint64_t kSignMask = 0x8000000000000000ULL;
    static const uint64_t kExponentMask = 0x7FF0000000000000ULL;
    static const uint64_t kSignificandMask = 0x000FFFFFFFFFFFFFULL;

    union {
        double d_;
        uint64_t u_;
    };
};

template <typename Allocator>
class Stack {
public:
    template<typename T>
    void Reserve(size_t count = 1) {
        if (static_cast<ptrdiff_t>(sizeof(T) * count) > (stackEnd_ - stackTop_))
            Expand<T>(count);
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
    T* Pop(size_t count) {
        stackTop_ -= count * sizeof(T);
        return reinterpret_cast<T*>(stackTop_);
    }

    template<typename T>
    void Expand(size_t count);

    Allocator* allocator_;
    Allocator* ownAllocator_;
    char* stack_;
    char* stackTop_;
    char* stackEnd_;
    size_t initialCapacity_;
};

template <> template <> void Stack<CrtAllocator>::Expand<char>(size_t count);   // 0x0000000140097640

inline char* dtoa(double value, char* buffer, int maxDecimalPlaces = 324) {
    Double d(value);
    if (d.IsZero()) {
        if (d.Sign())
            *buffer++ = '-';
        buffer[0] = '0';
        buffer[1] = '.';
        buffer[2] = '0';
        return &buffer[3];
    }
    else {
        if (value < 0) {
            *buffer++ = '-';
            value = -value;
        }
        int length, K;
        sub_0000000140091CA0(value, buffer, &length, &K);
        return sub_0000000140091F40(buffer, length, K, maxDecimalPlaces);
    }
}

} // namespace internal

class GenericStringBuffer {
public:
    char* Push(size_t count) { return stack_.Push<char>(count); }
    void Pop(size_t count) { stack_.Pop<char>(count); }

    internal::Stack<CrtAllocator> stack_;
};

class Writer {
public:
    bool WriteDouble(double d);

    GenericStringBuffer* os_;
    internal::Stack<CrtAllocator> level_stack_;
    int maxDecimalPlaces_;
    bool hasRoot_;
};

// 0x0000000140092100
bool Writer::WriteDouble(double d) {
    if (internal::Double(d).IsNanOrInf()) {
        return false;
    }

    char* buffer = os_->Push(25);
    char* end = internal::dtoa(d, buffer, maxDecimalPlaces_);
    os_->Pop(static_cast<size_t>(25 - (end - buffer)));
    return true;
}

} // namespace rapidjson
