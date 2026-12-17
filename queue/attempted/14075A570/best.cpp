#define IBLIS_NOINLINE __declspec(noinline)
namespace {
// 0x0000000140A6BCC0
static IBLIS_NOINLINE int UnknownVar64_11AD2E0(unsigned long long value){if(value<0x800000000ull){if(value<0x80)return 1;if(value<0x4000)return 2;if(value<0x200000)return 3;return value<0x10000000?4:5;}if(value<0x40000000000ull)return 6;if(value<0x2000000000000ull)return 7;if(value<0x100000000000000ull)return 8;return value<0x8000000000000000ull?9:10;}
}
struct Unknown_14074CA20{void* data;unsigned long long size;};
int sub_0000000140A6CFB0(Unknown_14074CA20**); // 0x0000000140A6CFB0
struct Child_14075A570;
int sub_000000014075AC60(Child_14075A570*); // 0x000000014075AC60
struct Message_14075A570{void* vtable;Unknown_14074CA20* unknown;unsigned flags;mutable int cached;unsigned long long first,second;Child_14075A570** children;int count; int ByteSize() const; Child_14075A570* At(int i)const{return children[i];}};
// Inferred generated-message size calculation. Actual private Varint64 body retains flags across its call.
// 0x000000014075A570
int Message_14075A570::ByteSize() const{auto self=this;int total=0;unsigned flags=self->flags;if((unsigned char)flags){if(flags&1)total=UnknownVar64_11AD2E0(self->first)+1;flags>>=1;if((unsigned char)flags&1)total+=UnknownVar64_11AD2E0(self->second)+1;}total+=self->count;for(int i=0;i<self->count;++i)total+=sub_000000014075AC60(self->At(i));if(self->unknown&&self->unknown->size)total+=sub_0000000140A6CFB0(const_cast<Unknown_14074CA20**>(&self->unknown));self->cached=total;return total;}

