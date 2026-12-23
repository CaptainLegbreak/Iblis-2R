// 0x00000001404CD4F0  RapidJSON internal::Stack<Allocator>::Expand<GenericValue> (stack.h, a 16-byte value) over the pool allocator; Resize and Realloc inlined

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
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

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Control_140BBD210;
struct sub_000000014064B710_Object;
struct Object_1407C8F40;
void sub_0000000140BBDAF0(Control_140BBD210* pControl, void* pMemory);   // 0x0000000140BBDAF0
void* sub_000000014064B670(sub_000000014064B710_Object* pPool, void* pOld, unsigned long long nSize, long long nKind);   // 0x000000014064B670
Object_1407C8F40* sub_00000001407C8F40(Object_1407C8F40* pMemory);   // 0x00000001407C8F40
extern sub_000000014064B710_Object g_0000000141D0B0D0;   // 0x0000000141D0B0D0
// iblis: differs its verified user 0x000000014064B670 takes it as this object
extern void* g_0000000141D0B0F0;   // 0x0000000141D0B0F0
extern _RTL_SRWLOCK g_0000000141D0B0F8;   // 0x0000000141D0B0F8

#include <new>

namespace rapidjson {

struct Value_1404CD4F0 { unsigned long long a[2]; };

// iblis: differs LTCG dropped the count argument of Expand, as its caller 0x00000001404CD240 has it
class CrtAllocator {
public:
    static const bool kNeedFree = true;
    void* Realloc(void* originalPtr, size_t originalSize, size_t newSize) {
        (void)originalSize;
        if (newSize == 0) {
            AcquireSRWLockExclusive(&g_0000000141D0B0F8);
            sub_0000000140BBDAF0(static_cast<Control_140BBD210*>(g_0000000141D0B0F0), originalPtr);
            ReleaseSRWLockExclusive(&g_0000000141D0B0F8);
            return 0;
        }
        return sub_000000014064B670(&g_0000000141D0B0D0, originalPtr, newSize, 1);
    }
};

namespace internal {

template <typename Allocator>
class Stack {
public:
    template<typename T>
    void Expand() {
        size_t k_ = 1; size_t& k = k_;   // the count of 1, known late: the original subtracts the size twice
        size_t newCapacity;
        char* pStack = stack_;
        if (pStack == 0) {
            pStack = 0;   // known here; the original materialises it again
            if (!allocator_) {
                ownAllocator_ = allocator_ = Create();
                pStack = stack_;
            }
            newCapacity = initialCapacity_;
        } else {
            newCapacity = stackEnd_ - pStack;
            newCapacity += (newCapacity + 1) / 2;
        }
        size_t newSize = (stackTop_ - pStack) + sizeof(T) * k;
        if (newCapacity < newSize)
            newCapacity = newSize;
        const size_t size = stackTop_ - pStack;

        char* p = static_cast<char*>(allocator_->Realloc(pStack, 0, newCapacity));
        stack_ = p;
        stackTop_ = p + size;
        stackEnd_ = p + newCapacity;
    }

    size_t GetSize() const { return static_cast<size_t>(stackTop_ - stack_); }

    static Allocator* Create() {
        void* p = GetAllocator()->Alloc(sizeof(Allocator), 16);
        return p ? reinterpret_cast<Allocator*>(sub_00000001407C8F40(static_cast<Object_1407C8F40*>(p))) : 0;
    }

    Allocator* allocator_;
    Allocator* ownAllocator_;
    char* stack_;
    char* stackTop_;
    char* stackEnd_;
    size_t initialCapacity_;
};

} // namespace internal
} // namespace rapidjson

// 0x00000001404CD4F0
template void rapidjson::internal::Stack<rapidjson::CrtAllocator>::Expand<rapidjson::Value_1404CD4F0>();
