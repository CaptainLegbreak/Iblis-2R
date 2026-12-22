#include "D2R/Allocator.h"
#include <string>
#include <vector>
#include <intrin.h>

void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs it is free: the memory is its argument

template <class T>
struct Allocator_1414B6370
{
    typedef T value_type;

    Allocator_1414B6370() {}
    template <class U> Allocator_1414B6370(const Allocator_1414B6370<U>&) {}
    T* allocate(size_t nCount);
    __forceinline void deallocate(T* pMemory, size_t nCount) { sub_00000001407C3A90(pMemory, nCount * sizeof(T)); }
};
// Clears the memory before it gives it back.
template <class T>
struct SecureAllocator_1414B6370
{
    typedef T value_type;

    SecureAllocator_1414B6370() {}
    template <class U> SecureAllocator_1414B6370(const SecureAllocator_1414B6370<U>&) {}
    T* allocate(size_t nCount);
    __forceinline void deallocate(T* pMemory, size_t nCount)
    {
        __stosb((unsigned char*)pMemory, 0, nCount * sizeof(T));
        sub_000000014157AA04(pMemory);
    }
};

struct Object_1414B6370
{
    char unk0x00[0x10];
    std::basic_string<char, std::char_traits<char>, Allocator_1414B6370<char> > sName;   // 0x10
    std::vector<unsigned char, Allocator_1414B6370<unsigned char> > aData;               // 0x30
    std::vector<unsigned char, SecureAllocator_1414B6370<unsigned char> > aSecret;       // 0x48

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_1414B6370(Object_1414B6370* pObject)
{
    delete pObject;
}

// 0x00000001414B6370 thunk vdtor:Object_1414B6370
