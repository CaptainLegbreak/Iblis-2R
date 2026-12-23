import sys,itertools; sys.path.insert(0,'/root/s/tx'); import x18d
S=dict(x18d.gen())
def gen():
    for k,na in itertools.product([a+b for a in('b','p','q','pq') for b in('0000','0100','0200','0010','0020','s000')],(0,1)):
        s=S[k]
        if na: s=s.replace('bool sub_00000001407E6080(','__declspec(noalias) bool sub_00000001407E6080(')
        yield k+str(na),s
