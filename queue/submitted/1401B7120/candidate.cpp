struct Ease_1401B7120{int mode;char unknown[0xC];long long current,total;};
// non-original: inferred bounded interpolation and five easing choices.
// 0x00000001401B7120
float sub_00000001401B7120(Ease_1401B7120* self){
  const float oneHome=1.f;float zero=0.f;
 float ratio=(float)self->current/(float)self->total;
 const float ratioHome=ratio;
 // non-original: a volatile-qualified selected read preserves the observed pointer-selected clamp memory load. Ordinary float homes and ratio>1 preserve NaN propagation; original qualifiers are unproved.
 float value;
 if(ratio<zero)value=zero;else{const volatile float* selected=ratio>1.f?&oneHome:&ratioHome;value=*selected;}
 float inverse=1.f-value;
 float result=zero;switch(self->mode){case 0:result=value;break;case 1:result=value*value;break;case 2:result=value*value*value;break;case 3:result=1.f-inverse*inverse;break;case 4:result=1.f-inverse*inverse*inverse;break;}return result;
}




