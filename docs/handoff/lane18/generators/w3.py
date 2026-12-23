from atom import w,W
from w2 import mk
B="struct Block_V\n{\n    TT a[NN];\n};\nstruct Element_V\n{\n    Block_V a[8];\n};\n"
n=0
for e in ("struct Element_V\n{\n    float a[32];\n};\n","struct Element_V\n{\n    unsigned long long a[16];\n};\n",B.replace("TT","double").replace("NN","2"),B.replace("TT","unsigned long long").replace("NN","2"),
 "struct Block_V\n{\n    float a[4];\n};\nstruct Element_V\n{\n    Block_V t0, t1, t2, t3, t4, t5, t6, t7;\n};\n","struct Matrix_V\n{\n    float a[4][4];\n};\nstruct Element_V\n{\n    Matrix_V tFirst;                        // 0x00\n    Matrix_V tSecond;                       // 0x40\n};\n","struct Element_V\n{\n    unsigned int nKey;                      // 0x00\n    int n04;                                // 0x04\n    unsigned long long a08[15];             // 0x08\n};\n"):
    mk('14057B970',f'c{n}',e,0); n+=1
