from atom import w,W
v='14010CF60'; X='_'+v
import re
for q in('30','62','26'):
    s=open(f'{W}{v}/p{q}.cpp').read()
    m=re.search(r"return Iterator_14010CF60\(nullptr, ([^,]+), ([^;]+)\);",s); print(q,m[1],'|',m[2],re.search(r"return Iterator_14010CF60\((?!nullptr).*",s)[0])
    n=0
    for x in("ppBuckets + nBuckets","ppFirst + nBuckets","ppBuckets + nBucketCount","ppFirst + nBucketCount","&ppFirst[nBuckets]"):
        for y in (m[2],"this","ppBuckets","ppFirst + nBuckets","nullptr","ppBuckets + nBuckets"):
            w(v,f'q{q}{n:02d}',s.replace(m[0],f"return Iterator{X}(nullptr, {x}, {y});")); n+=1
