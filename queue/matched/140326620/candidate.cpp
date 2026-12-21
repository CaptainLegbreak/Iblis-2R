#include <cstring>
// non-original: inferred unsigned buffered-output interface; class identity unknown.
struct Output_140326620 {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual int Overflow(int);
 char unknown[0x20]; char* cursor; char* limit;
};
// 0x0000000140326620
unsigned __int64 sub_0000000140326620(Output_140326620* output, const char* source, unsigned __int64 count)
{
 const char* start=source; const char* end=source+count;
 if(count) {
  char* destination=output->cursor;
  do {
   unsigned __int64 available=output->limit-destination;
   if(!available) {
    if(output->Overflow((unsigned char)*source)==-1) break;
    destination=output->cursor; ++source;
    available=output->limit-destination; --count;
   }
   unsigned __int64 copied=count<=available ? count:available;
   memcpy(destination,source,copied);
   output->cursor+=copied; source+=copied;
   destination=output->cursor; count=end-source;
  } while(count);
 }
 return source-start;
}
