import sys,itertools; sys.path.insert(0,'/root/s/tx'); import f03000_4 as a4
def gen():
    for l,t in a4.gen():
        if (' mem ' in l or ' rel ' in l) and ' s0 ' in l and 'N11' in l: yield l,t
