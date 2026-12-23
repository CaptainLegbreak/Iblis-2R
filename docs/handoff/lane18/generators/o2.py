from atom import w
from n1 import mk,CT
from n2 import CMP,N
UP="inline bool IsUpper(unsigned int c) { return c >= 'A' && c <= 'Z'; }\ninline int Lower(int c) { return IsUpper(c) ? c + 0x20 : c; }\n"
for v,c,f in(('140C41050','140C55350',1),('140C41220','140C556C0',0)):
    for na in(0,1):
        s=mk(v,c,f,UP,CMP[0],CT(v)[0],na)
        s=s.replace("String_140035890* sub_0000000140069E00(",N+"String_140035890* sub_0000000140069E00(",1)
        s=s.replace("            *pFriend = tFriends.pData[i];\n            bFound = true;","            bFound = true;\n            *pFriend = tFriends.pData[i];")
        w(v,f'e{na}',s)
v='140BC6020'
B=['''    while (nLimit-- != 0)
    {
        const int n1 = (unsigned char)Lower(*sz1++);
        const int n2 = (unsigned char)Lower(*sz2++);
        if (n1 == 0 || n1 != n2)
            return n1 - n2;
    }
    return 0;''','''    while (nLimit)
    {
        --nLimit;
        const int n1 = (unsigned char)Lower(*sz1++);
        const int n2 = (unsigned char)Lower(*sz2++);
        if (n1 == 0 || n1 != n2)
            return n1 - n2;
    }
    return 0;''','''    for (; nLimit; --nLimit)
    {
        const int n1 = (unsigned char)Lower(*sz1++);
        const int n2 = (unsigned char)Lower(*sz2++);
        if (n1 == 0 || n1 != n2)
            return n1 - n2;
    }
    return 0;''','''    int n1, n2;
    while (nLimit-- > 0)
    {
        n1 = (unsigned char)Lower(*sz1++);
        n2 = (unsigned char)Lower(*sz2++);
        if (n1 == 0 || n1 != n2)
            return n1 - n2;
    }
    return 0;''']
for k,b in enumerate(B): w(v,f'a{k}',UP+f"\n// Compares at most the given number of characters of two texts without regard to the case of the letters A to Z.\n// 0x0000000140BC6020\nint sub_0000000140BC6020(const char* sz1, const char* sz2, unsigned long long nLimit)\n{{\n{b}\n}}\n")
