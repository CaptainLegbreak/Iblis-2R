
## 2r-lanes0406-esk (esk), 2026-12-16 23:42:04

Nullable UTF16 equality181 B: closest source183 B, direct tail relocation displaced2 B so no numeric best reported. Boolean-return conjunction helper withbitwise& restores native SETNE byte tests; direct int-promoted& addedzero32 setup, &&helper made shortcircuit/nonleaf194. Positive-first Data accessor and separate SameData helper get183; remaining register/lifetime allocation keeps right defaultpointerRDX and right metadataR10D, versus native metadataEDX and recomputed right inline address. Const/mutable getter split227, reversed equalityoperands227, byte-oriented void storageview227; these addspilled-register pressure, reverted. Conditionalarm spelling inert183. Do not repeatflat grammar. Referenced callee7FC7D0 is absent fromfunction index; read only through own tail-reference proof, CoveredImage and next indexed7FC850 bound128 B. It is a nullable UTF16 equality helper with32-bit codeunit index, lastRET at7FC84B and4 paddingbytes; correct prototype bool(constwchar_t*,constwchar_t*) established, no raw output committed or new metadata claim. Compatibility: original-image guardedSHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered pages excluded; flags unchanged.

```cpp
bool sub_00000001407FC7D0(const wchar_t*,const wchar_t*); // 0x00000001407FC7D0
struct Blob_1407FCAD0 {char unknown[16];union {unsigned metadata;struct {unsigned length:30,reserved:1,externalFlag:1;};};unsigned padding;const wchar_t* external;const wchar_t* Data()const{return !externalFlag?(const wchar_t*)(this+1):external;}};
struct Handle_1407FCAD0 {Blob_1407FCAD0* value;};
// Non-original bool helper preserves the observed byte-width conjunction.
inline bool BothPresent_1407FCAD0(bool a,bool b){return a&b;}
// Non-original pointer-identity helper partitions the observed storage comparison from the later content comparison.
inline bool SameData_1407FCAD0(const Blob_1407FCAD0* a,const Blob_1407FCAD0* b){return a->Data()==b->Data();}
// Compares nullable reference-counted UTF16 values, treating null as empty.
// 0x00000001407FCAD0
bool sub_00000001407FCAD0(const Handle_1407FCAD0* p,const Handle_1407FCAD0* q){auto left=p->value,right=q->value;if(BothPresent_1407FCAD0(left!=nullptr,right!=nullptr)){if(left->length!=right->length)return false;if(SameData_1407FCAD0(left,right))return true;return sub_00000001407FC7D0(left->Data(),right->Data());}if(left)return *left->Data()==0;if(right)return *right->Data()==0;return true;}

```
