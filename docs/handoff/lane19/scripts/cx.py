import json,sys
s=json.load(open('/tmp/codexai.json'))
for k in sys.argv[1:]:
    for n in s:
        if n==k or n.startswith('AITHINK_Fn%s_'%k): print('#####',n,s[n][1])
