"""callctx.py FUNC CALLEE [n] : the n instructions before each call of CALLEE in FUNC, and the callee's first ones"""
import sys; X=sys.argv[1:]; sys.argv=['x']; exec(open('/home/claude/scripts/argcheck.py').read().split("if __name__=='__main__'")[0])
f,t=['0x%016X'%int(x,16) for x in X[:2]]; n=int(X[2]) if len(X)>2 else 10
L=dis(f)
for k,i in enumerate(L):
    if i.op_str=='0x%x'%int(t,16): print('\n'.join('  '+x.mnemonic+' '+x.op_str for x in L[max(0,k-n):k+2])); print('--')
print('CALLEE',F[t]['size'],F[t].get('state')); print('\n'.join('  '+x.mnemonic+' '+x.op_str for x in dis(t)[:int(X[3]) if len(X)>3 else 16]))
