#include <algorithm>
struct Record_1401B7560{char pad[0x214];short requiredLevel;};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
// iblis: differs concrete record return is verified by submitted14006CD90.
int sub_00000001401B7560(unsigned char,int); // 0x00000001401B7560
inline int Required(unsigned char version,int id){auto r=sub_000000014006CD90(version,id);int required=0x7fffffff;if(r)required=r->requiredLevel;return required;}
// 0x00000001402D2620
int sub_00000001402D2620(unsigned char version,int modifier,int level,int id){if(!modifier){int n=std::max(1,(level-Required(version,id))/4+1);return n<sub_00000001401B7560(version,id)?n:sub_00000001401B7560(version,id);}if(modifier<0){int required=Required(version,id);int span=std::max(1,99-required);int step=std::max(-(span/modifier),1);return std::max(1,(level-required)/step);}return modifier;}
