import re,os
J='/root/ftdl/json/v0.5.0/jsoncpp-src-0.5.0/'; O='/root/ftdl/pp/json0.5.0/'
def inc(p,seen):
    if p in seen: return ''
    seen.add(p); o=[]
    for l in open(p,encoding='latin1').read().replace('\r','').split('\n'):
        m=re.match(r'\s*#\s*include\s+[<"](json/\w+\.h|\w+\.h|json_\w+\.\w+)[">]',l)
        if m:
            for c in (J+'include/'+m[1],J+'include/json/'+m[1],J+'src/lib_json/'+m[1]):
                if os.path.exists(c): o.append(inc(c,seen)); break
            else: o.append(l)
        else: o.append(l)
    return '\n'.join(o)
PRE='''// iblis: eh:sc
#define NDEBUG
#include "D2R/Allocator.h"
inline void* __cdecl operator new(size_t n) { return GetAllocator()->Allocate(n, 16); }
inline void* __cdecl operator new[](size_t n) { return GetAllocator()->Allocate(n, 16); }
inline void __cdecl operator delete(void* p) noexcept { IAllocator* a = GetAllocator(); if (p) a->Free(p); }
inline void __cdecl operator delete[](void* p) noexcept { IAllocator* a = GetAllocator(); if (p) a->Free(p); }
inline void __cdecl operator delete[](void* p, size_t) noexcept { IAllocator* a = GetAllocator(); if (p) a->Free(p); }
'''
for f in ('json_reader','json_value','json_writer'): open(O+f+'.cpp','w').write(PRE+inc(J+'src/lib_json/%s.cpp'%f,set()))
