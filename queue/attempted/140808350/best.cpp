struct Words{unsigned*data;unsigned count,stride;};struct Generator{unsigned long long state;unsigned*words;unsigned index;};
void sub_00000001408088E0(unsigned*); // 0x00000001408088E0
void sub_0000000140816EE0(char*,void*,void*,void*); // 0x0000000140816EE0
// Non-original explicit physical range passthrough for canonical816EE0, otherwise observed generator index/stride loop.
// 0x0000000140808350
void sub_0000000140808350(Generator*self,Words*words,unsigned lo,unsigned hi){if(words->stride==4){struct Range{unsigned*data;unsigned count;};Range range{words->data,words->count};sub_0000000140816EE0(reinterpret_cast<char*>(&self->words),&range,reinterpret_cast<void*>(static_cast<unsigned long long>(lo)),reinterpret_cast<void*>(static_cast<unsigned long long>(hi)));return;}unsigned width=hi-lo+1;for(unsigned i=0;i<words->count;++i){unsigned*word;unsigned index;if(self->index<624){word=self->words+self->index;index=self->index+1;}else{sub_00000001408088E0(self->words);word=self->words;index=1;}auto value=*word%width;self->index=index;*reinterpret_cast<unsigned*>(reinterpret_cast<char*>(words->data)+i*words->stride)=value+lo;}}
