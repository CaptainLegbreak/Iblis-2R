import itertools
H='''// A shared text, after its count and length.
struct StringData_0000000140F88AF0
{
    char unk0x00[0x10];
    int nCapacity;   // 0x10: negative when the characters live elsewhere
    char unk0x14[0x0C];
    char aInline[0x08];   // 0x20: the characters, or the address of them
};
inline const char* Chars_0000000140F88AF0(const StringData_0000000140F88AF0* pData)
{
    @CH@
}
struct Ref
{
    StringData_0000000140F88AF0* pData;
};
void sub_00000001407E4FE0(Ref* self);   // 0x00000001407E4FE0
void sub_00000001407F01C0(const char* sz);   // 0x00000001407F01C0
struct String_1407E4C80;
void sub_00000001407E4C80(String_1407E4C80** ppString);   // 0x00000001407E4C80

struct Named_140F88940
{
    unsigned char pad00[0x14];
    unsigned short nFlags;                  // 0x14
    unsigned char pad16[0x68 - 0x16];
    Ref t68;                                // 0x68
    Ref t70;                                // 0x70
    unsigned char pad78[8];
    Ref t80;                                // 0x80
    unsigned char pad88[8];
    Ref t90;                                // 0x90
    unsigned char pad98[8];
    Ref tA0;                                // 0xA0
@M@};
'''
CH=['const char* sz = pData->aInline;\n    if (pData->nCapacity < 0)\n    {\n        sz = *(const char* const*)sz;\n    }\n    return sz;','return pData->nCapacity < 0 ? *(const char* const*)pData->aInline : pData->aInline;']
BD=['''    if (pText->pData)
    {
        const char* sz = Chars_0000000140F88AF0(pText->pData);
        if (sz && *sz)
        {
            sub_00000001407E4FE0(pText);
            sub_00000001407F01C0(Chars_0000000140F88AF0(pText->pData));
            sub_00000001407E4C80((String_1407E4C80**)pText);
        }
    }
''','''    if (!pText->pData)
        return;
    const char* sz = Chars_0000000140F88AF0(pText->pData);
    if (!sz || !*sz)
        return;
    sub_00000001407E4FE0(pText);
    sub_00000001407F01C0(Chars_0000000140F88AF0(pText->pData));
    sub_00000001407E4C80((String_1407E4C80**)pText);
''','''    const char* sz = pText->pData ? Chars_0000000140F88AF0(pText->pData) : nullptr;
    if (sz && *sz)
    {
        sub_00000001407E4FE0(pText);
        sub_00000001407F01C0(Chars_0000000140F88AF0(pText->pData));
        sub_00000001407E4C80((String_1407E4C80**)pText);
    }
''','''    const char* sz = pText->pData ? Chars_0000000140F88AF0(pText->pData) : nullptr;
    if (sz && *sz)
    {
        const char* szNew = nullptr;
        if (pText->pData)
        {
            sub_00000001407E4FE0(pText);
            szNew = Chars_0000000140F88AF0(pText->pData);
        }
        sub_00000001407F01C0(szNew);
        sub_00000001407E4C80((String_1407E4C80**)pText);
    }
''']
FL=['68','A0','70','80','90']
def gen():
    for (c,ch),(b,bd),form,fl,ret in itertools.product(enumerate(CH),enumerate(BD),range(8),range(4),range(3)):
        s=H.replace('@CH@',ch); m=''
        flg=['@->nFlags &= ~8;','@->nFlags &= 0xFFF7;','@->nFlags = @->nFlags & ~8;','unsigned short* pFlags = &@->nFlags;\n    *pFlags &= ~8;'][fl]
        pre=''; 
        if form==0:   # siblings returning bool
            r=bd.replace('return;','return true;')
            for f in FL: pre+='static inline bool Fix%s_140F88940(Named_140F88940* pThis)\n{\n    Ref* pText = &pThis->t%s;\n%s    return true;\n}\n'%(f,f,r)
            calls=['Fix%s_140F88940(@);'%f for f in FL]
        elif form==1:
            pre='static inline void Fix_140F88940(Ref* pText)\n{\n%s}\n'%bd; calls=['Fix_140F88940(&@->t%s);'%f for f in FL]
        elif form==2:
            pre='static inline bool Fix_140F88940(Ref* pText)\n{\n%s    return true;\n}\n'%bd.replace('return;','return true;'); calls=['Fix_140F88940(&@->t%s);'%f for f in FL]
        elif form==3:
            pre='static inline void Fix_140F88940(Ref& t)\n{\n%s}\n'%bd.replace('(pText)','(&t)').replace('**)pText','**)&t').replace('pText->','t.'); calls=['Fix_140F88940(@->t%s);'%f for f in FL]
        elif form in(4,5):
            m=''.join('    inline bool Fix%s()\n    {\n        Ref* pText = &t%s;\n%s        return true;\n    }\n'%(f,f,bd.replace('return;','return true;')) for f in FL); calls=['@->Fix%s();'%f for f in FL]
        elif form==6:
            if 'return;' in bd: continue
            calls=['{\n    Ref* pText = &@->t%s;\n%s    }'%(f,bd) for f in FL]
        elif form==7:
            for f in FL: pre+='static inline bool Fix%s_140F88940(Named_140F88940* pThis)\n{\n    Ref* pText = &pThis->t%s;\n%s    return true;\n}\n'%(f,f,bd.replace('return;','return true;'))
            calls=['Fix%s_140F88940(@);'%f for f in FL]
        body='    '+flg+'\n'+''.join('    '+x+'\n' for x in calls)+'    return true;\n'
        tail='// Puts the paths of a thing in order, each in place.\n// 0x0000000140F88940\n'
        if form in(5,): 
            m+='    bool sub_0000000140F88940();\n'; t='bool Named_140F88940::sub_0000000140F88940()\n{\n'+body.replace('@->','this->').replace('@','this')+'}\n'
        elif form==7:
            pre+='static inline bool All_140F88940(Named_140F88940* pNamed)\n{\n'+''.join('    '+x.replace('@','pNamed')+'\n' for x in calls)+'    return true;\n}\n'
            t='bool sub_0000000140F88940(Named_140F88940* pNamed)\n{\n    '+flg.replace('@','pNamed')+'\n    return All_140F88940(pNamed);\n}\n'
        else: t='bool sub_0000000140F88940(Named_140F88940* pNamed)\n{\n'+body.replace('@','pNamed')+'}\n'
        s=s.replace('@M@',m)+pre+tail+t
        if ret==1: s=s.replace('static inline','__forceinline').replace('    inline bool','    __forceinline bool')
        if ret==2: s='// iblis: std:c++17\n'+s
        yield '%d%d%d%d%d'%(c,b,form,fl,ret),s
