extern "C" void* memcpy(void*,const void*,unsigned long long);
void* sub_00000001407C3B00(unsigned long long); // 0x00000001407C3B00
void sub_00000001407C3A90(void*,unsigned long long); // 0x00000001407C3A90
#include <string>
template<class T> struct EngineAllocator_1407C3660 {
 using value_type=T;
 EngineAllocator_1407C3660() noexcept=default;
 template<class U> EngineAllocator_1407C3660(const EngineAllocator_1407C3660<U>&) noexcept {}
 T* allocate(unsigned long long n) {return (T*)sub_00000001407C3B00(n*sizeof(T));}
 void deallocate(T* p,unsigned long long n) {sub_00000001407C3A90(p,n*sizeof(T));}
};
// non-original: the target calls the canonical memcpy runtime for both trait operations.
struct Traits_1407C3660 : std::char_traits<char> {
 static char* move(char* d,const char* p,unsigned long long n) {return (char*)memcpy(d,p,n);}
};
namespace std {
 void _Xlength_error(const char*); // 0x00000001415473C8
 void _Xlen_string(); // 0x00000001407C20B0
}
using String_1407C3660=std::basic_string<char,Traits_1407C3660,EngineAllocator_1407C3660<char>>;
// 0x00000001407C3660
String_1407C3660* sub_00000001407C3660(String_1407C3660* pThis,const char* pData,unsigned long long nSize) {return &pThis->assign(pData,nSize);}
