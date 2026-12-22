
## 2r-lanes0406-esk (esk), 2026-12-16 23:14:46

Unattributed decimal parser188 B, source172 B. Native whitespace loop caches original sign-byte toR10D at each loop head and uses a separate top-tested skip loop; ours sign cache is moved after loop. Digit decoder exactly retains0-9/a-z/A-Z checks and base10 rejection. Overflow condition identical but native puts overflow block before multiply/add, ours opposite. Unsigned-character form, positive allowed-digit condition and sign-assignment-in-loop-condition all target-inert. No specific middleware identity proved: generic UCRT master parse_integer differs (errno/state/overflow algorithm), so do not classify from adjacency or arithmetic alone. Readonly source cursor observed; no end pointer update invented.

Compatibility: mandatory guarded original-imageSHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c;105 recovered pages excluded. No compiler flags/tool edits/game execution.

```cpp
struct Source_140BC4EB0 {const char* text;};
inline bool Space_140BC4EB0(char c){return c==' '||(unsigned char)(c-9)<=4;}
inline unsigned Digit_140BC4EB0(char c){if((unsigned char)(c-'0')<=9)return c-'0';if((unsigned char)(c-'a')<=25)return c-'a'+10;if((unsigned char)(c-'A')<=25)return c-'A'+10;return ~0u;}
// Parses a signed decimal token into an unsigned32 value, saturating on overflow.
// 0x0000000140BC4EB0
unsigned sub_0000000140BC4EB0(Source_140BC4EB0* source){auto p=source->text;char c=*p++;while(Space_140BC4EB0(c))c=*p++;char sign=c;if(c=='+'||c=='-')c=*p++;bool overflow=false;unsigned value=0;for(;;){auto digit=Digit_140BC4EB0(c);if(digit>=10)break;if(value>0x19999999u||(value==0x19999999u&&digit>5)){overflow=true;c=*p++;continue;}value=value*10+digit;c=*p++;}if(overflow)value=~0u;if(sign=='-'&&!overflow)value=0-value;return value;}

```

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 01:44:31Z

# 0x140BC4EB0 (lane 4, 2r-l4k9)

best.cpp has everything after the white-space loop identical, including the digit decoder, the overflow test and the sign. Only the white-space loop differs: the original has its own read block (movzx/inc/jmp head) after the two tests; ours always jumps back to the first read of the function, so 8 bytes are missing. The goto form (best.cpp) gives the loop-head alignment; while/for/do forms drop it. A switch on the six white-space characters is much worse. Untried: the first read written differently from the loop read so the compiler cannot merge them.
