#include <cstdint>
struct Node {unsigned hash;char pad4[0x24];const char* key;};
struct Bucket {int offset;char pad[12];Node* first;};
struct Table {char pad[0x30];Bucket* buckets;char pad38[8];unsigned mask;};
unsigned sub_0000000140B577D0(const char*); // 0x0000000140B577D0
int sub_00000001414E6E40(const char*,const char*); // 0x00000001414E6E40
inline int Invalid(Node* node) {return (reinterpret_cast<std::uintptr_t>(node)&1) || !node;}
struct Iterator {Node* node;Iterator():node(nullptr){} };
inline Iterator Begin(Bucket* bucket) {Iterator result;auto first=bucket->first;if(!Invalid(first))result.node=first;return result;}
// 0x00000001401F48F0
Node* sub_00000001401F48F0(Table* table,const char* key) {
 if(table->mask==~0u)return nullptr;
 auto hash=sub_0000000140B577D0(key);
 auto bucket=&table->buckets[hash&table->mask];
 Node* node=Begin(bucket).node;
 while(!Invalid(node)) {
  auto next=*reinterpret_cast<Node**>(reinterpret_cast<char*>(node)+bucket->offset+8);
  if(node->hash==hash && !sub_00000001414E6E40(node->key,key))return node;
  node=next;
 }
 return nullptr;
}
