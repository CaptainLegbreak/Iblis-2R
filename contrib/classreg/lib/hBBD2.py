from opl import *
V=0x140F37A80; F=[0x140F38330,0x140F38210,0x140F38220]
def b(o,w): return ann(cat(names(num(mk(V,{'EventSource':['NumberSettings(2, 0).With(NumberSettings("Inline", 0)).With(Settings(%s))'%fn(F[0])],'Times':'Settings(%s)'%fn(F[1]),'Payload':'Settings(%s)'%fn(F[2])},['nat','non','copy'],F,opt=o,w=w),'int'))),0x168)
if __name__=='__main__': opl(V,b)
