// iblis: eh:sc
// Scalar deleting destructor: an exception object of the C++ runtime.
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

extern void* g_0000000141557A80[];   // 0x0000000141557A80
struct __std_exception_data
{
    const char* pWhat;                      // 0x00
    bool bFree;                             // 0x08
};
void __std_exception_destroy(__std_exception_data* pData);   // 0x00000001414E2914
inline void operator delete(void* pMemory) noexcept { GetAllocator()->Free(pMemory); }
inline void operator delete(void* pMemory, unsigned long long) noexcept { GetAllocator()->Free(pMemory); }

namespace std
{
    class exception
    {
    public:
        virtual void* Destroy(unsigned int nFlags) noexcept;   // 0x0000000140A9F060
        virtual const char* what() const;   // 0x0000000140A9F040
        ~exception() noexcept { __std_exception_destroy(&tData); }

    private:
        __std_exception_data tData;         // 0x08
    };
}
class RuntimeError_1412C7330 : public std::exception
{
public:
    virtual ~RuntimeError_1412C7330() noexcept {}
};
class SystemError_1412C7330 : public RuntimeError_1412C7330
{
public:
    virtual ~SystemError_1412C7330() noexcept {}
};
class Error_1412C7330 : public SystemError_1412C7330
{
public:
    Error_1412C7330();
    virtual ~Error_1412C7330() noexcept {}
};

// The compiler's own deleting destructor of an exception class.
// 0x00000001412C7330 thunk vdtor:Error_1412C7330
Error_1412C7330::Error_1412C7330() {}
