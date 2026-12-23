import where
import sys,re,subprocess
import idx
for f in sys.argv[1:]:
    print('==',f); a=subprocess.run(['python3',where.HERE+'/da.py','0x'+f],capture_output=True,text=True).stdout.split('\n')
    for i,l in enumerate(a):
        m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)',l)
        if m:
            t=int(a[i+1].split()[0],16)+(1 if m[1]=='+' else -1)*int(m[2],16)
            for s in idx.secs:
                va=0x140000000+s[2]
                if va<=t<va+s[3]:
                    b=idx.img[s[4]+t-va:s[4]+t-va+120]; print(l,'%X'%t,s[0].strip(b'\0').decode(),b.split(b'\0')[0] if s[0][:6]==b'.rdata' and 'lea' in l else '' if s[0][:5]==b'.text' else b[:16].hex())
