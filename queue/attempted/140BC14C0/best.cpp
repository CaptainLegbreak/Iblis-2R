extern "C" void* memcpy(void*,const void*,unsigned long long);
void* sub_00000001407C3B00(unsigned long long); // 0x00000001407C3B00
void sub_00000001407C3A90(void*,unsigned long long); // 0x00000001407C3A90
#include <string>
template<class T> struct EngineAllocator_140BC14C0 {
 using value_type=T;
 EngineAllocator_140BC14C0() noexcept=default;
 template<class U> EngineAllocator_140BC14C0(const EngineAllocator_140BC14C0<U>&) noexcept {}
 T* allocate(unsigned long long n) {return (T*)sub_00000001407C3B00(n*sizeof(T));}
 void deallocate(T* p,unsigned long long n) {sub_00000001407C3A90(p,n*sizeof(T));}
};
// non-original: the target calls the canonical memcpy runtime for both trait operations.
struct Traits_140BC14C0 : std::char_traits<char> {
 static char* move(char* d,const char* p,unsigned long long n) {return (char*)memcpy(d,p,n);}
};
namespace std {
 void _Xlength_error(const char*); // 0x00000001415473C8
 void _Xlen_string(); // 0x00000001407C20B0
}
using String_140BC14C0=std::basic_string<char,Traits_140BC14C0,EngineAllocator_140BC14C0<char>>;
// Copy-constructs a string in place.
// 0x0000000140BC14C0
void sub_0000000140BC14C0(String_140BC14C0* pThis,const String_140BC14C0* pOther) {::new (static_cast<void*>(pThis)) String_140BC14C0(*pOther);}
