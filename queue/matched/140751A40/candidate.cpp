extern "C" int __cdecl _Tolower(int nChar, const void* pCtype);

class sub_0000000140751A40_Ctype
{
public:
    char Convert(char ch) const;

    char m_pad[0x10];
    char m_ctype[0x20];
};

// 0x0000000140751A40
char sub_0000000140751A40_Ctype::Convert(char ch) const
{
    return (char)_Tolower((unsigned char)ch, &m_ctype);
}
