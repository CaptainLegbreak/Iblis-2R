#include "D2R/Allocator.h"
#include <string>
#include <vector>
#include <intrin.h>

void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0
void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs it is free: the memory is its argument

template <class T>
struct Allocator_141427D40
{
    typedef T value_type;

    Allocator_141427D40() {}
    template <class U> Allocator_141427D40(const Allocator_141427D40<U>&) {}
    T* allocate(size_t nCount);
    __forceinline void deallocate(T* pMemory, size_t nCount) { sub_0000000140752EC0(pMemory, nCount * sizeof(T)); }
};
// Clears the memory before it gives it back.
template <class T>
struct SecureAllocator_141427D40
{
    typedef T value_type;

    SecureAllocator_141427D40() {}
    template <class U> SecureAllocator_141427D40(const SecureAllocator_141427D40<U>&) {}
    T* allocate(size_t nCount);
    __forceinline void deallocate(T* pMemory, size_t nCount)
    {
        __stosb((unsigned char*)pMemory, 0, nCount * sizeof(T));
        sub_00000001414E8158(pMemory);
    }
};

struct Object_141427D40
{
    char unk0x00[0x10];
    std::basic_string<char, std::char_traits<char>, Allocator_141427D40<char> > sName;   // 0x10
    std::vector<unsigned char, Allocator_141427D40<unsigned char> > aData;               // 0x30
    std::vector<unsigned char, SecureAllocator_141427D40<unsigned char> > aSecret;       // 0x48

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_141427D40(Object_141427D40* pObject)
{
    delete pObject;
}

// 0x0000000141427D40 thunk vdtor:Object_141427D40
