int sub_00000001414E6E40(const char*,const char*); // 0x00000001414E6E40
// 0x000000014028C300
int sub_000000014028C300(void*,const char*name){if(!sub_00000001414E6E40(name,"min"))return 0;if(!sub_00000001414E6E40(name,"max"))return 1;if(!sub_00000001414E6E40(name,"rand"))return 2;if(!sub_00000001414E6E40(name,"skill"))return 3;if(!sub_00000001414E6E40(name,"miss"))return 4;if(!sub_00000001414E6E40(name,"stat"))return 5;if(!sub_00000001414E6E40(name,"sklvl"))return 6;if(!sub_00000001414E6E40(name,"sksrc"))return 7;return !sub_00000001414E6E40(name,"cond")?8:-1;}
