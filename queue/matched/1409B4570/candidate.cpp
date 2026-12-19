using U64=unsigned long long;
struct Key_9B4570{char prefix[0x58];int first;char gap5c[8];int second;unsigned char flag;char gap69[0x110-0x69];int last;};
static inline U64 Hash_9B4570(U64 h){h=(h^(h>>33))*0xff51afd7ed558ccdull;h=(h^(h>>33))*0xc4ceb9fe1a85ec53ull;return h^(h>>33);}
// non-original observed key-field view, nested ordinary hash-combine operations.
// 0x00000001409B4570
U64 sub_00000001409B4570(const Key_9B4570*key){U64 h=Hash_9B4570(Hash_9B4570(static_cast<long long>(key->first))^Hash_9B4570(static_cast<long long>(key->second)));h=Hash_9B4570(h^Hash_9B4570(key->flag));return Hash_9B4570(h^Hash_9B4570(static_cast<long long>(key->last)));}
