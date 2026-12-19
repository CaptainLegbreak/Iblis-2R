struct RowA_14076BFA0{char pad[0x190];int state;char tail[0x2c];};
struct RowB_14076BFA0{char pad[8];int state;char tail[0x4c];};
struct RowC_14076BFA0{char pad[0xa0];int state;char tail[0x3c];};
struct State_14076BFA0{char p0[0x5f8];RowA_14076BFA0*a;char p600[8];int na;char p60c[0x6b8-0x60c];RowB_14076BFA0*b;char p6c0[8];int nb;char p6cc[0x700-0x6cc];RowC_14076BFA0*c;char p708[8];int nc;};
// 0x000000014076BFA0
void sub_000000014076BFA0(State_14076BFA0*s){for(int i=0;i<s->na;++i)s->a[i].state=0;for(int i=0;i<s->nb;++i)s->b[i].state=0;for(int i=0;i<s->nc;++i)s->c[i].state=0;}
