from atom import w
v='140BC5FB0'
B={
'p0':"inline bool IsUpper(unsigned int c) { return c >= 'A' && c <= 'Z'; }",
'p1':"inline bool IsUpper(unsigned int c) { return !(c < 'A' || c > 'Z'); }",
'p2':"inline int IsUpper(unsigned int c) { return c >= 65 && c <= 90; }",
'p3':"inline bool IsUpper(int c) { return (unsigned int)c >= 'A' && (unsigned int)c <= 'Z'; }",
'p4':"inline bool IsUpper(unsigned int c) { return (c - 'A') < 26u; }",
'p5':"inline bool IsUpper(char c) { const unsigned int n = c; return n >= 'A' && n <= 'Z'; }",
'p6':"inline bool IsUpper(wchar_t c) { return c >= 'A' && c <= 'Z'; }",
}
L={'a':"inline char Lower(char c) { return IsUpper(c) ? c + 0x20 : c; }",
'b':"inline char Lower(char c)\n{\n    if (IsUpper(c))\n        return c + ('a' - 'A');\n    return c;\n}",
'c':"inline unsigned char Lower(char c) { return IsUpper(c) ? (unsigned char)(c + 0x20) : (unsigned char)c; }",
'd':"inline int Lower(int c) { return IsUpper(c) ? c + 0x20 : c; }"}
C={'0':'''    int n1, n2;
    do
    {
        n1 = (unsigned char)Lower(*sz1++);
        n2 = (unsigned char)Lower(*sz2++);
    } while (n1 && n1 == n2);
    return n1 - n2;''','1':'''    while (true)
    {
        const char c1 = *sz1++;
        const char c2 = *sz2++;
        const int n1 = (unsigned char)Lower(c1);
        const int n2 = (unsigned char)Lower(c2);
        if (!n1 || n1 != n2)
            return n1 - n2;
    }'''}
for p,b in B.items():
    for l,q in L.items():
        for c,t in C.items():
            w(v,f'a{p}{l}{c}',b+"\n"+q+f"\n\n// Compares two texts without regard to the case of the letters A to Z.\n// 0x0000000140BC5FB0\nint sub_0000000140BC5FB0(const char* sz1, const char* sz2)\n{{\n{t}\n}}\n")
