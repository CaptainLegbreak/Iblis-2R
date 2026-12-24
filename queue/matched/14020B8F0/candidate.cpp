// Non-original minimal sorted key/value vector and insertion-range return model.
struct Entry_14020B870{int key,value;};struct Range{Entry_14020B870* first;Entry_14020B870* last;Entry_14020B870* end;};
struct Table_14020B870{Entry_14020B870* data;unsigned long long count,capacity;
 Range InsertGap(Entry_14020B870*); // 0x00000001401F8280
};
// 0x000000014020B8F0
Entry_14020B870* sub_000000014020B8F0(Table_14020B870* array,int key){auto begin=array->data;auto first=begin;auto last=begin+array->count;while(first!=last){auto middle=first+(last-first)/2;if(middle->key<key)first=middle+1;else last=middle;}if(first!=begin+array->count&&first->key==key)return nullptr;int index=(int)(first-begin);if(index<0)return nullptr;Entry_14020B870 value={key,0};auto range=array->InsertGap(begin+index);if(range.first==range.last)*range.last=value;else *range.first=value;return array->data+index;}

