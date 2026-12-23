exec(open('/home/claude/s/en.py').read()); A=set(sys.argv[1:])
def e(v,*a,**k):
    if not A or v in A: en(v,*a,**k)
V='''struct Vector3
{
    float x, y, z;
    Vector3() {}
    Vector3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
};
extern const Vector3 g_0000000141651040;   // 0x0000000141651040
'''
S=V+'''struct Record_1405AD3F0
{
    Vector3 tPosition@0@;                 // 0x00
    float f0C = 191.0f;
    float f10 = 191.0f;
    float f14 = 191.0f;
    float f18 = 191.0f;
    float f1C = 1.0f;
    float a20[3];                        // 0x20
    int n2C = -1;
    float f30 = 4.0f;
    int n34 = -1;
    int n38 = 0;
    bool b3C;                            // 0x3C
    bool b3D = false;
    @1@
    unsigned int nEntity@2@;              // 0x40
    int n44@3@;                           // 0x44
    Vector3 tScale@4@;                    // 0x48

    @5@
};
'''
G='g_0000000141651040'
CT=['Record_1405AD3F0(Vector3 t = %s) : tScale(t) { nEntity = 0xFFFFF; n44 = 2; }','Record_1405AD3F0(Vector3 t = %s) { tScale = t; nEntity = 0xFFFFF; n44 = 2; }',
'Record_1405AD3F0() : Record_1405AD3F0(%s) {}\n    Record_1405AD3F0(Vector3 t) : tScale(t) { nEntity = 0xFFFFF; n44 = 2; }',
'Record_1405AD3F0() : Record_1405AD3F0(%s) {}\n    Record_1405AD3F0(const Vector3 t) { tScale = t; nEntity = 0xFFFFF; n44 = 2; }',
'Record_1405AD3F0(float x = %s.x, float y = %s.y, float z = %s.z) : tScale(x, y, z) { nEntity = 0xFFFFF; n44 = 2; }'.replace('%s',G),
'Record_1405AD3F0() : Record_1405AD3F0(%s, 0xFFFFF) {}\n    Record_1405AD3F0(Vector3 t, unsigned int nEntity_) : tScale(t) { nEntity = nEntity_; n44 = 2; }',
'Record_1405AD3F0() { Vector3 t = %s; tScale = t; nEntity = 0xFFFFF; n44 = 2; }',
'Record_1405AD3F0(unsigned int nEntity_ = 0xFFFFF, Vector3 t = %s) : tScale(t) { nEntity = nEntity_; n44 = 2; }',
'static Vector3 One() { return %s; }\n    Record_1405AD3F0(Vector3 t = One()) : tScale(t) { nEntity = 0xFFFFF; n44 = 2; }',
'static Vector3 One() { return %s; }\n    Record_1405AD3F0() : tScale(One()) { nEntity = 0xFFFFF; n44 = 2; }']
CT=[c.replace('%s',G) for c in CT]
C=[['{0.0f, 0.0f, 0.0f}'],['short n3E = 0;'],['',' = 0xFFFFF'],['',' = 2'],[''],CT]
S=S.replace('    Vector3() {}','    @6@').replace('    Vector3(float fX','    Vector3(float fX')
C.append(['Vector3() {}','Vector3() = default;','Vector3() {}\n    Vector3(const Vector3& t) : x(t.x), y(t.y), z(t.z) {}'])
F=['Vector3 tPosition{0.0f, 0.0f, 0.0f};','float f0C = 191.0f;','float f10 = 191.0f;','float f14 = 191.0f;','float f18 = 191.0f;','float f1C = 1.0f;','float a20[3];','int n2C = -1;','float f30 = 4.0f;','int n34 = -1;','int n38 = 0;','bool b3C;','bool b3D = false;','short n3E = 0;']
VS=[]
for cut in (14,13,12,11,8,7,6,1):
  for hc in ('','    Head() {}\n'):
    for ct in CT[:2]+CT[6:7]+CT[9:]:
      for ent in (0,1,2):
        c=ct
        dec='    unsigned int nEntity;\n    int n44;\n'
        if ent==1: dec='    unsigned int nEntity = 0xFFFFF;\n    int n44 = 2;\n'; c=c.replace('nEntity = 0xFFFFF; n44 = 2;','')
        if ent==2: dec='    Tail tTail;\n'; c=c.replace('nEntity = 0xFFFFF; n44 = 2;','')
        VS.append(V+'struct Head\n{\n'+''.join('    '+f+'\n' for f in F[:cut])+hc+'};\nstruct Tail { unsigned int nEntity = 0xFFFFF; int n44 = 2; };\nstruct Record_1405AD3F0\n{\n    Head tHead;\n'+''.join('    '+f+'\n' for f in F[cut:])+dec+'    Vector3 tScale;\n    '+c+'\n};\n')
C=[VS]; S='@0@'
PV=['struct Vector3\n{\n    float x, y, z;\n};\nextern const Vector3 g_0000000141651040;   // 0x0000000141651040\n',
'struct Vector2 { float x, y; };\nstruct Vector3\n{\n    Vector2 xy; float z;\n};\nextern const Vector3 g_0000000141651040;   // 0x0000000141651040\n',
'struct Vector3\n{\n    float a[3];\n};\nextern const Vector3 g_0000000141651040;   // 0x0000000141651040\n',
'struct Vector3\n{\n    float x, y, z;\n};\nextern Vector3 g_0000000141651040;   // 0x0000000141651040\n']
VS=[]
CX=['Record_1405AD3F0() : tScale(g_0000000141651040) { nEntity = 0xFFFFF; n44 = 2; }','Record_1405AD3F0() { tScale = g_0000000141651040; nEntity = 0xFFFFF; n44 = 2; }','Record_1405AD3F0(Vector3 t = g_0000000141651040) : tScale(t) { nEntity = 0xFFFFF; n44 = 2; }','Record_1405AD3F0(const Vector3& t = g_0000000141651040) : tScale(t) { nEntity = 0xFFFFF; n44 = 2; }','Record_1405AD3F0() : Record_1405AD3F0(g_0000000141651040) {}\n    Record_1405AD3F0(const Vector3& t) : tScale(t) { nEntity = 0xFFFFF; n44 = 2; }','Record_1405AD3F0() { nEntity = 0xFFFFF; n44 = 2; }']
for pv in PV:
  z='Vector3 tPosition{0.0f, 0.0f, 0.0f};' if 'a[3]' not in pv and 'xy' not in pv else 'Vector3 tPosition{};'
  for cut in (14,0):
    for ct in CX:
        VS.append(pv+('struct Head\n{\n'+''.join('    '+f+'\n' for f in [z]+F[1:cut])+'};\n' if cut else '')+'struct Record_1405AD3F0\n{\n'+('    Head tHead;\n' if cut else '')+''.join('    '+f+'\n' for f in ([z]+F[1:])[cut:])+'    unsigned int nEntity;\n    int n44;\n    Vector3 tScale'+(' = g_0000000141651040' if ct==CX[5] else '')+';\n    '+ct+'\n};\n')
C=[VS]; S='@0@'
if __name__=='__main__':
    e('1405AD3F0','Record_1405AD3F0',S,C,Ps=['nnn'],arg='n',umove='inline',copyr='inline',change='inline')
