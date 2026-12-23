// Non-original minimal sorted key/value vector and insertion-range return model.
struct Entry_140250C10{int key,value;};struct Range{Entry_140250C10* first;Entry_140250C10* last;Entry_140250C10* end;};
struct Table_140250C10{Entry_140250C10* data;unsigned long long count,capacity;
 Range InsertGap(Entry_140250C10*); // 0x000000014023D3A0
};
// 0x0000000140250C90
Entry_140250C10* sub_0000000140250C90(Table_140250C10* array,int key){auto begin=array->data;auto first=begin;auto last=begin+array->count;while(first!=last){auto middle=first+(last-first)/2;if(middle->key<key)first=middle+1;else last=middle;}if(first!=begin+array->count&&first->key==key)return nullptr;int index=(int)(first-begin);if(index<0)return nullptr;Entry_140250C10 value={key,0};auto range=array->InsertGap(begin+index);if(range.first==range.last)*range.last=value;else *range.first=value;return array->data+index;}

