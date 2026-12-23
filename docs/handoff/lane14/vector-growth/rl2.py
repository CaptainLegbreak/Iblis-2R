from rl import *
W=set(sys.argv[1:])
def do(v,*a,**k):
    if not W or v in W: put(v,unit(v,*a,**k))
def entt(v,E,src,desc,args='',params='',sigh=False,mode='push',**k):
    if W and v not in W: return
    g=GR.split('\ntemplate decltype(auto)')[0]
    if mode=='push': g=g.replace('{A}','{E}').replace('{P}','{E}&&')
    elif mode=='none': g=g.replace('{A}','').replace(', {P} tValue','').replace(', std::forward<>(tValue)','')
    else: g=g.replace('{A}',args).replace('{P}',mode)
    st='entt::storage_adapter_mixin<entt::basic_storage<entt::entity, {E}>>' if sigh else 'entt::basic_storage<entt::entity, {E}>'
    inst='\x00'+g+'''

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it

template '''+('decltype(auto)' if sigh else '{E}&')+'\n// '+a16(v)+'\n'+(('entt::sigh_storage_mixin<'+st+'>') if sigh else st)+'::emplace<'+args+'>('+('entt::registry& tOwner, ' if sigh else '')+'const entt::entity nEntity'+(', '+params if params else '')+');'
    put(v,unit(v,E,src,inst,desc,inc='#define ENTT_PAGE_SIZE 1024\n#include "entt/entt.hpp"\n',**k))
DE="EnTT 3.6 (MIT): basic_storage<T>::emplace: adds a component to the storage's vector and the entity to its sparse set."
DS="EnTT 3.6 (MIT): sigh_storage_mixin<T>::emplace: adds a component for an entity and tells the construction listeners."
if __name__=='__main__':
    S=lambda v,b: f'struct Component_{v}\n{{\n    {b}\n}};\n'
    for v,x in (('140592150','bool bValue = true'),('1408B9320','unsigned char nValue = 0xFF')): entt(v,'Component_'+v,S(v,x+';'),DE,change='inline')
    entt('1408BB970','Component_1408BB970',S('1408BB970','int aValues[11];'),DE,change='1408B79D0')
    N=lambda v,c: f'struct Component_{v}\n{{\n    int aValues[2];\n\n    {c}\n}};\n'
    entt('1406EF2D0','Component_1406EF2D0',N('1406EF2D0','Component_1406EF2D0() = default;\n    explicit Component_1406EF2D0(int);'),DS,sigh=True,mode='none',change='1406F6320')
    entt('1406FA430','Component_1406FA430',N('1406FA430','Component_1406FA430() = default;\n    explicit Component_1406FA430(int);'),DS,args='const Component_1406FA430&',params='const Component_1406FA430& tValue',mode='const {E}&',sigh=True,change='1406F6320')
