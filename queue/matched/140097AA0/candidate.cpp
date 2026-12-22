// 0x0000000140097AA0  RapidJSON internal::Stack<CrtAllocator>::Expand<char> (stack.h), Resize and CrtAllocator::Realloc inlined

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Inlined from the allocator's file by LTCG; its caller 0x140BB4A70 is verified with the same body.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

void* sub_000000014157A9FC(void* pMemory, unsigned long long nSize);   // 0x000000014157A9FC
// iblis: differs this is realloc: the new block it returns is stored as the buffer
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs this is free: the block to release is passed in rcx

#include <new>

namespace rapidjson {

class CrtAllocator {
public:
    static const bool kNeedFree = true;
    void* Realloc(void* originalPtr, size_t originalSize, size_t newSize) {
        (void)originalSize;
        if (newSize == 0) {
            sub_000000014157AA04(originalPtr);
            return 0;
        }
        return sub_000000014157A9FC(originalPtr, newSize);
    }
};

namespace internal {

template <typename Allocator>
class Stack {
public:
    template<typename T>
    void Expand(size_t count) {
        size_t k_ = 1; size_t& k = k_;
        size_t newCapacity;
        if (stack_ == 0) {
            if (!allocator_)
                ownAllocator_ = allocator_ = new (GetAllocator()->Alloc(sizeof(Allocator), 16)) Allocator();
            newCapacity = initialCapacity_;
        } else {
            newCapacity = GetCapacity();
            newCapacity += (newCapacity + 1) / 2;
        }
        size_t newSize = GetSize(); newSize += sizeof(T) * k;
        if (newCapacity < newSize)
            newCapacity = newSize;

        Resize(newCapacity);
    }

    void Resize(size_t newCapacity) {
        const size_t size = GetSize();
        stack_ = static_cast<char*>(allocator_->Realloc(stack_, GetCapacity(), newCapacity));
        stackTop_ = stack_ + size;
        stackEnd_ = stack_ + newCapacity;
    }

    size_t GetSize() const { return static_cast<size_t>(stackTop_ - stack_); }
    size_t GetCapacity() const { return static_cast<size_t>(stackEnd_ - stack_); }

    Allocator* allocator_;
    Allocator* ownAllocator_;
    char* stack_;
    char* stackTop_;
    char* stackEnd_;
    size_t initialCapacity_;
};

} // namespace internal
} // namespace rapidjson

struct Level_140097AA0 { unsigned long long a[2]; };
// 0x0000000140097AA0
template void rapidjson::internal::Stack<rapidjson::CrtAllocator>::Expand<Level_140097AA0>(size_t count);
