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

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

template '''+('decltype(auto)' if sigh else '{E}&')+'\n// '+a16(v)+'\n'+(('entt::sigh_storage_mixin<'+st+'>') if sigh else st)+'::emplace<'+args+'>('+('entt::registry& tOwner, ' if sigh else '')+'const entt::entity nEntity'+(', '+params if params else '')+');'
    put(v,unit(v,E,src,inst,desc,inc='#define ENTT_PAGE_SIZE 1024\n#include "entt/entt.hpp"\n',**k))
DE="EnTT 3.6 (MIT): basic_storage<T>::emplace: adds a component to the storage's vector and the entity to its sparse set."
DS="EnTT 3.6 (MIT): sigh_storage_mixin<T>::emplace: adds a component for an entity and tells the construction listeners."
if __name__=='__main__':
    S=lambda v,b: f'struct Component_{v}\n{{\n    {b}\n}};\n'
    for v,x in (('1405237C0','bool bValue = true'),('140847E20','unsigned char nValue = 0xFF')): entt(v,'Component_'+v,S(v,x+';'),DE,change='inline')
    entt('14084A470','Component_14084A470',S('14084A470','int aValues[11];'),DE,change='140686760')
    N=lambda v,c: f'struct Component_{v}\n{{\n    int aValues[2];\n\n    {c}\n}};\n'
    entt('14067F6A0','Component_14067F6A0',N('14067F6A0','Component_14067F6A0() = default;\n    explicit Component_14067F6A0(int);'),DS,sigh=True,mode='none',change='1406866F0')
    entt('14068A800','Component_14068A800',N('14068A800','Component_14068A800() = default;\n    explicit Component_14068A800(int);'),DS,args='const Component_14068A800&',params='const Component_14068A800& tValue',mode='const {E}&',sigh=True,change='1406866F0')
