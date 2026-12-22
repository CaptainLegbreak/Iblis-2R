// Non-original minimal sorted key/value vector and insertion-range return model.
struct Entry{int key,value;};struct Range{Entry* first;Entry* last;Entry* end;};
struct Array{Entry* data;unsigned long long count,capacity;
 Range InsertGap(Entry*); // 0x000000014023D3A0
};
// 0x0000000140250C90
Entry* sub_0000000140250C90(Array* array,int key){auto begin=array->data;auto first=begin;auto last=begin+array->count;while(first!=last){auto middle=first+(last-first)/2;if(middle->key<key)first=middle+1;else last=middle;}if(first!=begin+array->count&&first->key==key)return nullptr;int index=(int)(first-begin);if(index<0)return nullptr;Entry value={key,0};auto range=array->InsertGap(begin+index);if(range.first==range.last)*range.last=value;else *range.first=value;return array->data+index;}

