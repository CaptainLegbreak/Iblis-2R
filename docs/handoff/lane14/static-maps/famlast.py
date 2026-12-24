import os,subprocess
t=open('/home/claude/iblis-2r/work/140625FE0/candidate.cpp').read()
import re,sys
a=sys.argv[1]
t=t.replace('    __forceinline String_1400357E0(const String_1400357E0& tOther);\n','    __forceinline String_1400357E0(const char* szText, unsigned long long nLength);\n    __forceinline String_1400357E0(const String_1400357E0& tOther);\n')
t=t.replace('__forceinline String_1400357E0::String_1400357E0(const String_1400357E0& tOther)\n','__forceinline String_1400357E0::String_1400357E0(const char* szText, unsigned long long nLength)\n{\n    sub_000000014005CDB0(this, szText, *szText ? nLength : 0);\n}\n__forceinline String_1400357E0::String_1400357E0(const String_1400357E0& tOther)\n',1)
t=t.replace('{ "None", 3 }','{ { g_%s, 4 }, 3 }'%a).replace('extern "C" int atexit','// "None", from another unit: its length is known here but its text is not.\nextern const char g_%s[];   // 0x%s\nextern "C" int atexit'%(a,a),1)
open('/home/claude/iblis-2r/work/140625FE0/candidate.cpp','w').write(t)
