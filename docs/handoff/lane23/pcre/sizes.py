import re,json
s=open('/root/pcre/s8.41/pcre_ucd.c',errors='replace').read(); s=re.sub(r'/\*.*?\*/','',s,flags=re.S); Z={}
for m in re.finditer(r'PRIV\((\w+)\)\s*\[\s*\]\s*=\s*\{(.*?)\n\s*\};',s,re.S):
    b=m[2]; b=re.sub(r'#.*','',b); Z['_pcre_'+m[1]]=b.count('{') if '{' in b else len([x for x in b.split(',') if x.strip()])
Z.update(_pcre_utf8_table1=6,_pcre_utf8_table2=6,_pcre_utf8_table3=6,_pcre_utf8_table4=64,_pcre_ucp_gentype=30)
json.dump(Z,open('/root/pcre/sizes.json','w'),indent=0); print(Z)
