// Part of the C++ library's std::deque, as JsonCpp 0.5.0's Json::Reader uses it. The body is the library's own (MSVC 14.28).
// iblis: eh:sc

#include <deque>
#include <memory>
#include <string>

template <> void std::_Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> void* std::_Allocate<16, std::_Default_allocate_traits, 0>(const size_t nBytes);   // 0x0000000140752F30

class JsonValue_1412DD920;
// std::deque<Json::Value*>::~deque
// 0x00000001412DD190
void sub_00000001412DD190(std::deque<JsonValue_1412DD920*>* pDeque)
{
    pDeque->~deque();
}
