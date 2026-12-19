// Reserves room for at least nCapacity characters in an engine-allocated string; a request below the current
// capacity only shrinks a heap buffer back into the small buffer when the text fits.
extern "C" void* memcpy(void*,const void*,unsigned long long);
void* sub_00000001407C3B00(unsigned long long); // 0x00000001407C3B00
void sub_00000001407C3A90(void*,unsigned long long); // 0x00000001407C3A90
#include <string>
template<class T> struct EngineAllocator_141532C90 {
 using value_type=T;
 EngineAllocator_141532C90() noexcept=default;
 template<class U> EngineAllocator_141532C90(const EngineAllocator_141532C90<U>&) noexcept {}
 T* allocate(unsigned long long n) {return (T*)sub_00000001407C3B00(n*sizeof(T));}
 void deallocate(T* p,unsigned long long n) {sub_00000001407C3A90(p,n*sizeof(T));}
};
// non-original: the target calls the canonical memcpy runtime for the trait copies.
struct Traits_141532C90 : std::char_traits<char> {
 static char* copy(char* d,const char* p,unsigned long long n) {return (char*)memcpy(d,p,n);}
 static char* move(char* d,const char* p,unsigned long long n) {return (char*)memcpy(d,p,n);}
};
namespace std {
 void _Xlength_error(const char*); // 0x00000001415473C8
 void _Xlen_string(); // 0x00000001407C20B0
}
using String_141532C90=std::basic_string<char,Traits_141532C90,EngineAllocator_141532C90<char>>;
// 0x0000000141532C90
void sub_0000000141532C90(String_141532C90* pThis,unsigned long long nCapacity) {pThis->reserve(nCapacity);}
