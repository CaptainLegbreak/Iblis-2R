 
#include <string>

typedef void (*PFNFree_1414B23B0)(void* pBlock);
typedef void (*PFN1414B6A70)();
extern PFNFree_1414B23B0 g_0000000141C761F0;   // 0x0000000141C761F0
extern PFN1414B6A70 g_0000000141C761F8;   // 0x0000000141C761F8
void sub_00000001414F7728();   // 0x00000001414F7728
void sub_00000001414E8158(void* pBlock);   // 0x00000001414E8158
// iblis: differs the release routine receives the block to free in rcx here; the hook it stands in for takes the same pointer.

typedef void* (*PFNAllocate_1414B1B60)(size_t nBytes);

// The library's allocator: goes through the two hooks when they are set, and to the C library otherwise.
template <class T>
struct Allocator_1414B1B60
{
    typedef T value_type;

    Allocator_1414B1B60() {}
    template <class U> Allocator_1414B1B60(const Allocator_1414B1B60<U>&) {}

    T* allocate(size_t nCount)
    {
        const PFNAllocate_1414B1B60 pfn = reinterpret_cast<PFNAllocate_1414B1B60>(g_0000000141C761F8);
        if (pfn)
            return static_cast<T*>(pfn(nCount * sizeof(T)));
        return static_cast<T*>(reinterpret_cast<PFNAllocate_1414B1B60>(sub_00000001414F7728)(nCount * sizeof(T)));
    }
    void deallocate(T* p, size_t)
    {
        if (p)
        {
            if (g_0000000141C761F0)
                g_0000000141C761F0(p);
            else
                sub_00000001414E8158(p);
        }
    }
     
    template <class U> bool operator==(const Allocator_1414B1B60<U>&) const { return true; }
    template <class U> bool operator!=(const Allocator_1414B1B60<U>&) const { return false; }
};

// A wide string of the library. The class of its own only gives the constructor a name; it adds nothing.
struct WString_1414B1B60 : std::basic_string<wchar_t, std::char_traits<wchar_t>, Allocator_1414B1B60<wchar_t>>
{
    WString_1414B1B60(const wchar_t* pText);   // 0x00000001414B1B60
};

// Makes a wide string from a text that ends in a zero.
// 0x00000001414B1B60
WString_1414B1B60::WString_1414B1B60(const wchar_t* pText) : std::basic_string<wchar_t, std::char_traits<wchar_t>, Allocator_1414B1B60<wchar_t>>(pText)
{
}
