
## 2r-lanes0709-esk (esk), 2026-12-16 20:46:07

246B normalized (raw253,7-byte droppedassertmessage),20 differing bytes all stable-end/lower-high RBX/R11 register exchange. Algorithm performs independent lower_bound and upper_bound over16B unsigned-key entries, then checks first/second/limit and asserts range keys. Originalstable endRBX, lower-highR11; candidate stableendR11, lower-highRBX. Pair-valued EqualRange wrapper, keyvalue vsconstref, C++17 inert. Allbranches/operations align after normalizing sameassert setup. Fullsource below; tool rawdistance1007, normalized20B residue.

```cpp
// iblis: std:c++17
#include "D2Assert.h"
struct Entry {unsigned key;int first,second,limit;};
struct Entries {Entry* data;unsigned long long size;};
inline Entry* Lower(Entry* first,Entry* last,unsigned key){while(first!=last){auto middle=first+(last-first)/2;if(middle->key<key)first=middle+1;else last=middle;}return first;}
inline Entry* Upper(Entry* first,Entry* last,unsigned key){while(first!=last){auto middle=first+(last-first)/2;if(key<middle->key)last=middle;else first=middle+1;}return first;}
struct Range {Entry* first;Entry* last;};
inline Range EqualRange(Entry* first,Entry* last,unsigned key){return {Lower(first,last,key),Upper(first,last,key)};}
// 0x00000001402CB570
int sub_00000001402CB570(Entries* entries,unsigned key,int first,int second,int limit){auto begin=entries->data;auto end=begin+entries->size;auto range=EqualRange(begin,end,key);for(auto p=range.first;p!=range.last;++p){D2_ASSERT(p->key==key);if(p->first==first&&p->second==second&&p->limit>=limit)return 0;}return 1;}

```
