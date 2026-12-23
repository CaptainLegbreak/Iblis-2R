import sys,itertools; sys.path.insert(0,'/root/s/tx'); import g2
def gen():
    s=dict(g2.ec0())['ab1']
    i=s.index('        const char* pRead = pWrite;'); j=s.index('        *pWrite = 0;\n')
    HP='''__forceinline char Next_1407E4EC0(const char*& p) { char c = *p; ++p; return c; }
__forceinline char Take_1407E4EC0(const char** p) { char c = **p; ++*p; return c; }
__forceinline unsigned char Map_1407E4EC0(unsigned char c) { unsigned char n = g_0000000141DE7930[c]; return n == 0 ? c : n; }
__forceinline unsigned char Esc_1407E4EC0(const char*& p) { unsigned char c = *p; if (c) { unsigned char n = g_0000000141DE7930[c]; ++p; return n == 0 ? c : n; } return 0; }
'''
    HEAD=[('for (char c = *pRead; c; c = *pRead)',0),('while (*pRead)',1),('for (; *pRead;)',1),('for (; *pRead; ++pWrite)',2),('for (char c = *pRead; c; c = *pRead, ++pWrite)',3)]
    GET=['*pRead++','Next_1407E4EC0(pRead)','Take_1407E4EC0(&pRead)','*(pRead++)']
    ESC=['''                unsigned char nEscaped = *pRead;
                if (!nEscaped)
                    break;
                ++pRead;
                *pWrite@ = Map_1407E4EC0(nEscaped);
''','''                if (!*pRead)
                    break;
                *pWrite@ = Map_1407E4EC0(*pRead++);
''','''                if (*pRead == 0)
                    break;
                *pWrite@ = Map_1407E4EC0(*pRead);
                ++pRead;
''','''                unsigned char nEscaped = *pRead++;
                if (!nEscaped)
                    break;
                *pWrite@ = Map_1407E4EC0(nEscaped);
''','''                if (!*pRead)
                    break;
                *pWrite@ = Map_1407E4EC0(Next_1407E4EC0(pRead));
''','''                unsigned char nEscaped = Next_1407E4EC0(pRead);
                if (!nEscaped)
                    break;
                *pWrite@ = Map_1407E4EC0(nEscaped);
''']
    for (h,k),g,(ei,e),neg in itertools.product(HEAD,GET,enumerate(ESC),(0,1)):
        if k in(0,3) and g!='*pRead++': continue
        inc='' if k>=2 else '++'
        L='        const char* pRead = pWrite;\n        '+h+'\n        {\n'
        L+= '            ++pRead;\n' if k in(0,3) else '            char c = %s;\n'%g
        A="                *pWrite%s = c;\n"%inc; E=e.replace('@',inc)
        L+= ("            if (c == '\\\\')\n            {\n"+E+"            }\n            else\n            {\n"+A+"            }\n        }\n") if neg else ("            if (c != '\\\\')\n            {\n"+A+"            }\n            else\n            {\n"+E+"            }\n        }\n")
        t=s[:i]+L+s[j:]
        # helpers after table
        q=t.index('// Resolves backslash'); t=t[:q]+HP+'\n'+t[q:]
        yield '%d%s%d%d'%(HEAD.index((h,k)),g[:4],ei,neg),t
