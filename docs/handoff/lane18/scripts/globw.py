"""globw.py VA.. : what a function writes or calls, to judge noalias: rip-relative stores, stores through registers, calls"""
import sys,subprocess,re
for v in sys.argv[1:]:
    o=subprocess.run(['python3','/home/claude/scripts/disimg.py',v],capture_output=True,text=True).stdout.split('\n')
    w=[l for l in o if re.search(r'^\w+ (?:mov\w*|movups|movss|movsd|inc|dec|add|sub|or|and|xadd|lock.*|stos.*) (?:\w+ ptr )?\[(?!rsp)',l)]
    print(o[0],'| rip stores:',[l for l in w if 'rip' in l][:6],'| stores:',len(w),[l for l in w if 'rip' not in l][:6],'| calls:',[l.split('call ')[1] for l in o if 'call ' in l][:10], '| args',len(o))
