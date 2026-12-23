"""lockfix.py VA... : rewrite a source's Interlocked weak-lock loop with std::atomic<int> (count's address taken, re-read each pass).
in: queue/attempted/VA/best.cpp, out: /home/user/v/w/VA.cpp"""
import re,sys
R='/home/claude/iblis-2r/queue/attempted/%s/best.cpp'
for v in sys.argv[1:]:
    s=open(R%v).read()
    s=re.sub(r'^extern "C"[^\n;]*_Interlocked(CompareExchange|ExchangeAdd|Decrement|Increment)\([^;]*;[^\n]*\n','',s,flags=re.M)
    s=re.sub(r'^#pragma intrinsic\([^\n]*_Interlocked[^\n]*\n','',s,flags=re.M)
    s=re.sub(r'\b(?:(?:long|int) volatile|volatile (?:long|int))\s+(\w+)\s*;',lambda m:'std::atomic<int> '+m[1]+';' ,s)
    s=re.sub(r'\b(?:long volatile|volatile long)\s+(\w+)\s*,\s*(\w+)\s*;',r'std::atomic<int> \1, \2;',s)
    s=re.sub(r'_InterlockedExchangeAdd\(&([\w>.\-]+), ?-1\)',r'\1.fetch_sub(1)',s)
    s=re.sub(r'_InterlockedDecrement\(&([\w>.\-]+)\)',r'(\1.fetch_sub(1) - 1)',s)
    s=re.sub(r'_InterlockedCompareExchange\(&([\w>.\-]+), ?(\w+) ?\+ ?1, ?\2\) ?== ?\2',r'\1.compare_exchange_strong(\2, \2 + 1)',s)
    s=re.sub(r'_InterlockedCompareExchange\(&([\w>.\-]+), ?(\w+) ?\+ ?1, ?\2\) ?!= ?\2',r'!\1.compare_exchange_strong(\2, \2 + 1)',s)
    s=re.sub(r'\blong (n\w+) = ([\w>.\-]*(?:[Uu]ses|strong)\w*);',r'int \1 = \2.load();',s)
    s=re.sub(r'(?<!long )(?<!unsigned )\blong (n\w*);',r'int \1;',s); s=re.sub(r'\blong (n\w+)( = [^;]*fetch_sub)',r'int \1\2',s)
    s=re.sub(r'\blong (n\w*[Ww]eak\w*)\s*;',r'std::atomic<int> \1;',s)
    # for(;;) { load; if zero fail; if (cas) ok; }  ->  do { load; if zero fail; } while (!cas); ok;
    s=re.sub(r'for \(;;\)\s*\{\s*int (\w+) = ([^;]+);\s*if \(\1 == 0\)\s*return false;\s*if \((\S+compare_exchange_strong\(\1, \1 \+ 1\))\)\s*return true;\s*\}',
        r'int \1;\n        do\n        {\n            \1 = \2;\n            if (\1 == 0)\n                return false;\n        } while (!\3);\n        return true;',s)
    s=re.sub(r'(\w+) = ([\w>.\-]*(?:[Uu]ses|strong));',r'\1 = \2.load();',s)
    s='#include <atomic>\n'+s
    open('/home/user/v/w/%s.cpp'%v,'w').write(s)
    print(v,'Interlocked left' if '_Interlocked' in s else 'ok', s.count('compare_exchange'))
