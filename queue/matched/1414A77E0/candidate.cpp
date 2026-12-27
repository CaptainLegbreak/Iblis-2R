// Part of the C++ library's std::deque, as JsonCpp 0.5.0's Json::Reader uses it. The body is the library's own (MSVC 14.28).
// iblis: eh:sc

#include <deque>
#include <memory>
#include <string>

template <> void std::_Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> void* std::_Allocate<16, std::_Default_allocate_traits, 0>(const size_t nBytes);   // 0x0000000140752F30

// Json::Reader::ErrorInfo
struct ErrorInfo_1414A75B0
{
    int nTokenType;            // 0x00, the token: its type, start and end
    const char* pTokenStart;   // 0x08
    const char* pTokenEnd;     // 0x10
    std::string message_;      // 0x18
    const char* extra_;        // 0x38
};
[[noreturn]] void sub_00000001414A7AC0();   // 0x00000001414A7AC0
[[noreturn]] void sub_0000000140751550();   // 0x0000000140751550

// std::deque<Json::Reader::ErrorInfo>
struct Deque_1412DD230
{
    typedef ErrorInfo_1414A75B0* Block;                      // one block: one entry
    void* pProxy;                           // 0x00
    Block* ppMap;                           // 0x08
    size_t nMapSize;                        // 0x10
    size_t nOffset;                         // 0x18
    size_t nSize;                           // 0x20

    size_t max_size() const { return SIZE_MAX / sizeof(ErrorInfo_1414A75B0); }
    // std::allocator's allocate, for the map.
    static Block* Allocate(size_t nCount)
    {
        if (nCount > SIZE_MAX / sizeof(Block))
            sub_0000000140751550();
        return static_cast<Block*>(std::_Allocate<16>(nCount * sizeof(Block)));
    }
    void GrowMap(size_t nCount);
};

// std::deque::_Growmap: grows the map by at least nCount pointers; its size stays a power of two.
// 0x00000001414A77E0
void Deque_1412DD230::GrowMap(size_t /*nCount*/)
{
    size_t nCount = 1;   // whole-program optimization: every caller asks for one more
    size_t nNewSize = 0 < nMapSize ? nMapSize : 1;
    while (nNewSize - nMapSize < nCount || nNewSize < 8)
    {
        if (max_size() / 1 - nNewSize < nNewSize)
            sub_00000001414A7AC0();
        nNewSize *= 2;
    }
    nCount = nNewSize - nMapSize;

    size_t nFirst = nOffset / 1;
    Block* ppNew = Allocate(nMapSize + nCount);
    Block* pp = ppNew + nFirst;

    pp = std::uninitialized_copy(ppMap + nFirst, ppMap + nMapSize, pp);   // the first block to the end
    if (nFirst <= nCount)
    {
        pp = std::uninitialized_copy(ppMap, ppMap + nFirst, pp);   // the rest
        std::_Uninitialized_value_construct_n_unchecked1(pp, nCount - nFirst);
        std::_Uninitialized_value_construct_n_unchecked1(ppNew, nFirst);
    }
    else
    {
        std::uninitialized_copy(ppMap, ppMap + nCount, pp);
        pp = std::uninitialized_copy(ppMap + nCount, ppMap + nFirst, ppNew);
        std::_Uninitialized_value_construct_n_unchecked1(pp, nCount);
    }

    if (ppMap != nullptr)
        std::_Deallocate<16, 0>(ppMap, nMapSize * sizeof(Block));

    ppMap = ppNew;
    nMapSize += nCount;
}
