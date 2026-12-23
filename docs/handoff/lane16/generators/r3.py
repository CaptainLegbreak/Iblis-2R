import itertools,re,sys; sys.path.insert(0,'/root/s/tx'); import r1,r2
IMP='''extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageA(unsigned long dwFlags, const void* pSource, unsigned long dwMessageId, unsigned long dwLanguageId, char* pBuffer, unsigned long nSize, char** pArguments);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
'''
MK2='''__forceinline Text_X Make2_X(const char* sz)
{
    if (sz && *sz)
        return Make_X(sz);
    return Text_X();
}
struct New_X : Text_X
{
    __forceinline New_X(const char* sz)
    {
        if (sz && *sz)
        {
            Raw_X tRaw;
            Text_X& t = *(Text_X*)sub_00000001407E4900((String_1407E4900*)&tRaw, sz);
            p = t.p;
            t.p = nullptr;
            sub_000000014061D0E0((SharedRef_0000000140614050*)&t, nullptr);
        }
    }
};
'''
F='''
// The system's words for the last error, without the line ends after them.
// 0x0000000140808E10
Text_X sub_0000000140808E10()
{
    char* szMessage;
    @L@
    if (!szMessage)
        return Text_X();
    @LOOP@
    @T@
    LocalFree(szMessage);
    return tText;
}
'''
L=['unsigned long n = FormatMessageA(0x1100, nullptr, GetLastError(), 0x400, (char*)&szMessage, 0, nullptr);']
LP=['''while (n != 0)
    {
        --n;
        if (szMessage[n] != '\\n' && szMessage[n] != '\\r')
            break;
        szMessage[n] = 0;
    }''','''for (unsigned long i = n; i-- != 0;)
    {
        if (szMessage[i] != '\\n' && szMessage[i] != '\\r')
            break;
        szMessage[i] = 0;
    }''','''while (n != 0 && (szMessage[n - 1] == '\\n' || szMessage[n - 1] == '\\r'))
        szMessage[--n] = 0;''','''while (n != 0)
    {
        --n;
        const char c = szMessage[n];
        if (c != '\\n' && c != '\\r')
            break;
        szMessage[n] = 0;
    }''']
T=['Text_X tText = Make2_X(szMessage);','New_X tText(szMessage);','Text_X tText;\n    if (szMessage && *szMessage)\n        tText = Make_X(szMessage);']
L+=['const unsigned long nError = GetLastError();\n    unsigned long n = FormatMessageA(0x1100, nullptr, nError, 0x400, (char*)&szMessage, 0, nullptr);']
def G():
    for (m,mc),(d,dt),(li,l),(ti,t),r in itertools.product([(2,r1.MC[2]),(1,r1.MC[1])],enumerate(r1.DT),enumerate(LP),enumerate(T),(0,1)):
        s=r1.head('X')+IMP+r1.REF.replace('@MC@',mc).replace('@DT@',dt)+MK2+F.replace('@L@',L[r]).replace('@LOOP@',l).replace('@T@',t)
        for c in (0,1):
            yield '%d%d%d%d%d%d'%(m,d,li,ti,r,c),(s if c else s.replace('// iblis: std:c++17\n','')).replace('_X','_140808E10')
def gen():
    yield from G()
    for k,x in r2.gen(G=G()):
        if 'n' in k: continue
        yield k,x
