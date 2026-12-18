// MSVC STL numpunct-style name getter (prebuilt msvcp code): returns a new string built from the C string held at
// +0x28. Written from the disassembly with a minimal std::basic_string (inline construction, out-of-line assign).

namespace std
{
template <class T> struct char_traits;
template <class T> class allocator;

template <class E, class Tr, class A>
class basic_string
{
public:
    basic_string(const E* pText)
    {
        nSize = 0;
        nCapacity = 7;
        tBuffer.aBuffer[0] = E();
        assign(pText);
    }
    basic_string(const basic_string& tOther);
    basic_string& assign(const E* const pText);

    union
    {
        E aBuffer[8];
        E* pData;
    } tBuffer;                                       // +0x00
    unsigned long long nSize;                        // +0x10
    unsigned long long nCapacity;                    // +0x18
};
}

typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>> sub_00000001412C81F4_String;

struct sub_00000001412C81F4_Facet
{
    char _unk0x00[0x28];
    const wchar_t* pName;                     // +0x28

    sub_00000001412C81F4_String sub_00000001412C81F4() const;
};

// 0x00000001412C81F4
sub_00000001412C81F4_String sub_00000001412C81F4_Facet::sub_00000001412C81F4() const
{
    return sub_00000001412C81F4_String(pName);
}
