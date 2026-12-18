// rapidjson 1.1 (MIT) GenericDocument::Bool, the SAX handler: pushes a bool value on the document's stack
// (+0x20; internal::Stack::Push with Expand 0x1400AADE0 and PushUnsafe's two asserts, stack.h lines 130/131) and
// builds GenericValue(bool) in place (flags kTrueFlag 10 / kFalseFlag 9). Written as the placeholder function on
// the document; the member is out of line in the image.
#include "D2Assert.h"

typedef unsigned long long size_t;
typedef long long ptrdiff_t;

inline void* operator new(size_t, void* pWhere) noexcept
{
    return pWhere;
}

namespace rapidjson
{
enum
{
    kFalseFlag = 9,
    kTrueFlag = 10,
};

class GenericValue
{
public:
    explicit GenericValue(bool b) : data_()
    {
        data_.f.flags = b ? kTrueFlag : kFalseFlag;
    }

private:
    struct Flag
    {
        char payload[14];
        unsigned short flags;
    };

    union Data
    {
        Flag f;
        unsigned long long aRaw[2];
    };

    Data data_;
};

namespace internal
{
class Stack
{
public:
    template <typename T>
    void Expand(size_t count);   // 0x00000001400AADE0

    template <typename T>
    __forceinline T* Push(size_t count = 1)
    {
        // Expand the stack if needed
        if (static_cast<ptrdiff_t>(sizeof(T) * count) > (stackEnd_ - stackTop_))
            Expand<T>(count);

        return PushUnsafe<T>(count);
    }

    template <typename T>
    __forceinline T* PushUnsafe(size_t count = 1)
    {
#line 130 "package_cache\\RapidJSON\\1.1.0.3\\include\\rapidjson\\internal\\stack.h"
        D2_ASSERT(stackTop_);
#line 131 "package_cache\\RapidJSON\\1.1.0.3\\include\\rapidjson\\internal\\stack.h"
        D2_ASSERT(static_cast<ptrdiff_t>(sizeof(T) * count) <= (stackEnd_ - stackTop_));
        T* ret = reinterpret_cast<T*>(stackTop_);
        stackTop_ += sizeof(T) * count;
        return ret;
    }

private:
    void* allocator_;
    void* ownAllocator_;
    char* stack_;
    char* stackTop_;
    char* stackEnd_;
    size_t initialCapacity_;
};
}

class GenericDocument
{
public:
    bool Bool(bool b)
    {
        new (stack_.template Push<GenericValue>()) GenericValue(b);
        return true;
    }

private:
    char aValue[0x10];                                 // +0x00, the root GenericValue
    void* allocator_;                                  // +0x10
    void* ownAllocator_;                               // +0x18
    internal::Stack stack_;                            // +0x20
};
}

// 0x00000001400AED10
bool sub_00000001400AED10(rapidjson::GenericDocument* pDocument, bool b)
{
    return pDocument->Bool(b);
}
