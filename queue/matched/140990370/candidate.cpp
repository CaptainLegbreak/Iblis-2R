struct Entry_140990370{char data[16];int value;int pad;};
struct List_140990370{unsigned count;int pad;Entry_140990370*entries;};
struct Part_140990370{char head[16];List_140990370 list;char tail[16];};
struct Writer_140990370{void*context;int error;int pad;int mode;int pad2;Part_140990370 parts[2];};
int sub_000000014098F9C0(List_140990370*,void*,int*); // 0x14098F9C0
// non-original: inferred Writer/Part nested list view; outer48B Parts grounded in verifiedA030C0.
// 0x140990370
void sub_0000000140990370(Writer_140990370*w,int value){if(w->error)return;auto context=w->context;int result;if(w->mode==1){int output;auto l=&w->parts[0].list;if(l->count)w->parts[0].list.entries[(unsigned long long)l->count-1].value=value;result=sub_000000014098F9C0(l,context,&output);if(!result){l=&w->parts[1].list;if(l->count)w->parts[1].list.entries[(unsigned long long)l->count-1].value=value;result=sub_000000014098F9C0(l,context,&output);}}else result=6;if(result)w->error=result;}



