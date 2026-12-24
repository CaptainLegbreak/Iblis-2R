struct Grid{char prefix[0x18];unsigned long long*cells;int*rowOffsets;};
struct Extra{char pad[0x38];unsigned long long simple;char pad40[0x18];unsigned long long complex;};struct Owner{char pad[0x68];int width,height;char pad70[0x18];Extra*extra;};
// 0x00000001402B38E0
void sub_00000001402B38E0(Owner*owner,Grid*flags,Grid*types,int skipColumn,int skipRow){auto extra=owner->extra;long long width=owner->width+(skipColumn==0);long long height=owner->height+(skipRow==0);if(height>0)for(long long y=0;y<height;++y)for(long long x=0;x<width;++x){switch(static_cast<int>(types->cells[types->rowOffsets[y]+x])){case 3:++extra->simple;break;case 10:case 11:
// non-original: explicit signed mask view preserves the observed sign-extended bit31 test.
if(flags->cells[flags->rowOffsets[y]+x]&static_cast<unsigned long long>(-0x80000000ll))extra->complex+=6;else ++extra->simple;break;default:break;}}}
