from opl import *
V=0x140FBBD50; F=[0x140FBC600,0x140FBC4E0,0x140FBC4F0]
def b(o,w): return ann(cat(names(num(mk(V,{'EventSource':['NumberSettings(2, 0).With(NumberSettings("Inline", 0)).With(Settings(%s))'%fn(F[0])],'Times':'Settings(%s)'%fn(F[1]),'Payload':'Settings(%s)'%fn(F[2])},['nat','non','copy'],F,opt=o,w=w),'int'))),0x168)
if __name__=='__main__': opl(V,b)
