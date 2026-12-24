extern "C" void* memcpy(void*,const void*,unsigned long long);
void* sub_0000000140752F30(unsigned long long); // 0x0000000140752F30
void sub_0000000140752EC0(void*,unsigned long long); // 0x0000000140752EC0
#include <string>
template<class T> struct EngineAllocator_140B47180 {
 using value_type=T;
 EngineAllocator_140B47180() noexcept=default;
 template<class U> EngineAllocator_140B47180(const EngineAllocator_140B47180<U>&) noexcept {}
 T* allocate(unsigned long long n) {return (T*)sub_0000000140752F30(n*sizeof(T));}
 void deallocate(T* p,unsigned long long n) {sub_0000000140752EC0(p,n*sizeof(T));}
};
// non-original: the target calls the canonical memcpy runtime for both trait operations.
struct Traits_140B47180 : std::char_traits<char> {
 static char* move(char* d,const char* p,unsigned long long n) {return (char*)memcpy(d,p,n);}
};
namespace std {
 void _Xlength_error(const char*); // 0x00000001414B8D88
 void _Xlen_string(); // 0x0000000140751570
}
using String_140B47180=std::basic_string<char,Traits_140B47180,EngineAllocator_140B47180<char>>;
// Copy-constructs a string in place.
// 0x0000000140B47180
void sub_0000000140B47180(String_140B47180* pThis,const String_140B47180* pOther) {::new (static_cast<void*>(pThis)) String_140B47180(*pOther);}
