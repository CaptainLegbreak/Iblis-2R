import itertools,sys; sys.path.insert(0,'/root/s/tx'); import f9
B=dict(f9.gen()); 
OLD='    const char* pText = Data1_140F9CFF0(p);\n    return pText && *pText;\n'
H={'a':'    bool b = false;\n    const char* pText = Data1_140F9CFF0(p);\n    if (pText)\n        b = *pText != 0;\n    return b;\n',
'b':'    const char* pText = Data1_140F9CFF0(p);\n    return pText ? *pText != 0 : false;\n',
'c':'    const char* pText = Data1_140F9CFF0(p);\n    if (!pText)\n        return false;\n    return *pText != 0;\n',
'd':'    const char* pText = Data1_140F9CFF0(p);\n    if (pText && *pText)\n        return true;\n    return false;\n',
'e':'    const char* pText = Data1_140F9CFF0(p);\n    const bool bEmpty = !pText || *pText == 0;\n    return !bEmpty;\n',
'f':'    const char* pText = Data1_140F9CFF0(p);\n    int n = 0;\n    if (pText && *pText)\n        n = 1;\n    return n != 0;\n',
'g':'    const char* pText = Data1_140F9CFF0(p);\n    const char* pFirst = pText && *pText ? pText : nullptr;\n    return pFirst != nullptr;\n',
'h':'    return Data1_140F9CFF0(p) && *Data1_140F9CFF0(p);\n',
'i':'    return Data1_140F9CFF0(p) != nullptr && Data1_140F9CFF0(p)[0] != 0;\n'}
def gen():
    for h,d1,d2,t,g in itertools.product(H,'sqrt','sqt',('h','x'),'02'):
        k='h'; s=B[d1+d2+k+g+'0']; assert OLD in s
        s=s.replace(OLD,H[h])
        if t=='x': s=s.replace('    if (HasText','    const bool bText = HasText').replace('bText = HasText_140F9CFF0(pString))','bText = HasText_140F9CFF0(pString);\n    if (bText)').replace('bText = HasText_140F9CFF0(pObject->pName))','bText = HasText_140F9CFF0(pObject->pName);\n    if (bText)')
        yield h+d1+d2+t+g,s
