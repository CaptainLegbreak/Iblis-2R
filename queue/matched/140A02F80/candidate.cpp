struct Entry_140A02F80{char data[16];int value;int pad;};
struct List_140A02F80{unsigned count;int pad;Entry_140A02F80*entries;};
struct Part_140A02F80{char head[16];List_140A02F80 list;char tail[16];};
struct Writer_140A02F80{void*context;int error;int pad;int mode;int pad2;Part_140A02F80 parts[2];};
int sub_0000000140A025D0(List_140A02F80*,void*,int*); // 0x140A025D0
// non-original: inferred Writer/Part nested list view; outer48B Parts grounded in verifiedA030C0.
// 0x140A02F80
void sub_0000000140A02F80(Writer_140A02F80*w,int value){if(w->error)return;auto context=w->context;int result;if(w->mode==1){int output;auto l=&w->parts[0].list;if(l->count)w->parts[0].list.entries[(unsigned long long)l->count-1].value=value;result=sub_0000000140A025D0(l,context,&output);if(!result){l=&w->parts[1].list;if(l->count)w->parts[1].list.entries[(unsigned long long)l->count-1].value=value;result=sub_0000000140A025D0(l,context,&output);}}else result=6;if(result)w->error=result;}



