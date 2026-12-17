
## 2r-lanes0709-esk (esk), 2026-12-17 00:06:53

Versioned class record78690 rateCC; player-only, fallbackinput. Overflow-aware ratio thresholds input>100000,rate>10000; masked16 compare640; unsigned input/100, signedrate/100, or64 product/100. Initial inline int Ratio225B vs219: three return-add paths use EDX then MOVEAX2B each rather than native directRAX/EAX. Flattening source and returning unsigned32 small results restores exact219B/instruction bodies, but moves shared64 division block from native+4E to+77:83byte layout distance, reviewed direct219.cpp. Explicit goto wideProduct samebody/layout. Changing helper return64 made234/233 and worse. Six valid compare experiments plus one syntax error compilation; all preserved intries. No flags modified.
