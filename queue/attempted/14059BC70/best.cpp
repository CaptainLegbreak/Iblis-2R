void sub_000000014091C340(void*); // 0x000000014091C340
// iblis: differs the owned object is passed in rcx, as in verified14057E370.
struct Pair_14059BC70 { int x,y; };
struct Owned_14059BC70 {
 void* p;
 Owned_14059BC70(Owned_14059BC70&& o):p(o.p){o.p=nullptr;}
 Owned_14059BC70& operator=(Owned_14059BC70&& o){void* q=o.p;o.p=nullptr;if(p)sub_000000014091C340(p);p=q;return *this;}
 ~Owned_14059BC70(){if(p)sub_000000014091C340(p);}
};
struct Entry_14059BC70 {
 int a;Pair_14059BC70 b;int c,d;Owned_14059BC70 owned;
 Entry_14059BC70(Entry_14059BC70&& o):a(o.a),b(o.b),c(o.c),d(o.d),owned(static_cast<Owned_14059BC70&&>(o.owned)){}
 Entry_14059BC70& operator=(Entry_14059BC70&& o){b=o.b;c=o.c;a=o.a;d=o.d;owned=static_cast<Owned_14059BC70&&>(o.owned);return *this;}
};
struct Vector_14059BC70 { char unk0[0x38];Entry_14059BC70* pBegin;Entry_14059BC70* pEnd; };
// 0x000000014059BC70
void sub_000000014059BC70(Vector_14059BC70* pVector,unsigned long long nIndex)
{
 Entry_14059BC70 temporary(static_cast<Entry_14059BC70&&>(pVector->pEnd[-1]));
 pVector->pBegin[nIndex]=static_cast<Entry_14059BC70&&>(temporary);
 pVector->pEnd[-1].~Entry_14059BC70();
 --pVector->pEnd;
}
