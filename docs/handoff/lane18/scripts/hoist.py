import sys,re
# hoist.py VA MODE [field numbers...]; MODE group|top|before:N (local just before field N's if, per group)
va,mode=sys.argv[1],sys.argv[2]
p=f'/home/claude/iblis-2r/work/{va}/candidate.cpp'; s=open(p).read()
ns=[int(m) for m in re.findall(r'\*default_instance_->field(\d+)_',s)]
for n in ns:
    s=re.sub(r'(inline const (\w+)& field%d\()\) const \{\n      return field%d_ != NULL \? \*field%d_ : \*default_instance_->'%(n,n,n),
             r'\1const Object_%s* default_instance) const {\n      return field%d_ != NULL ? *field%d_ : *default_instance->'%(va,n,n),s)
L=f"const Object_{va}* default_instance = default_instance_;"
cut=s.index(f"int Object_{va}::ByteSize() const"); pre_,s=s[:cut],s[cut:]
for n in ns: s=s.replace(f"this->field{n}());",f"this->field{n}(default_instance));")
if mode=='top':
    s=s.replace("  int total_size = 0;\n\n",f"  int total_size = 0;\n\n  // read once for the function, as the image does (LTCG)\n  {L}\n\n",1)
elif mode=='group':
    out=[];cur=None
    parts=re.split(r'(  if \(_has_bits_\[\d+ / 32\] & \(0xffu << \(\d+ % 32\)\)\) \{\n)',s)
    r=parts[0]
    for i in range(1,len(parts),2):
        body=parts[i+1]; grp=body.split('\n  }\n')[0]
        if '(default_instance))' in grp: r+=parts[i]+f"    // read once for the group, as the image does (LTCG)\n    {L}\n"+body
        else: r+=parts[i]+body
    s=r
elif mode.startswith('before:'):
    for n in mode[7:].split(','):
        i=s.index(f'    // optional .'); j=s.index(f' field{n} = {n};\n')
        k=s.rindex('    // optional',0,j)
        s=s[:k]+f"    // read once, as the image does (LTCG)\n    {L}\n"+s[k:]
open(p,'w').write(pre_+s)
