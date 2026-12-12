extern "C" int __cdecl _Toupper(int nChar, const void* pCtype);

class sub_00000001407C25E0_Ctype
{
public:
    char Convert(char ch) const;

    char m_pad[0x10];
    char m_ctype[0x20];
};

// 0x00000001407C25E0
char sub_00000001407C25E0_Ctype::Convert(char ch) const
{
    return (char)_Toupper((unsigned char)ch, &m_ctype);
}
