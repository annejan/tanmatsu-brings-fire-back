// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pax_gfx.h"
#include "pax_fonts.h"
#include "synthwave.h"
#include "chakrapetchmedium.h"
int main(int n,char**a){ (void)n;
 pax_buf_t b; pax_buf_init(&b,NULL,800,480,PAX_BUF_16_565RGB);
 synthwave(&b); FILE*f=fopen("static.raw","wb"); fwrite(pax_buf_get_pixels(&b),2,800*480,f); fclose(f);
 for(int i=0;i<23;i++){ synthwave_step(&b); if(i==0||i==3||i==7||i==20||i==21){char s[32]; sprintf(s,"step%02d.raw",i); 
   if(i==7) pax_draw_text(&b,0xFFFFFFFF,&chakrapetchmedium,16,30,444,"Mounting AppFS filesystem...");
   f=fopen(s,"wb"); fwrite(pax_buf_get_pixels(&b),2,800*480,f); fclose(f);} }
 // the texts: white on black, green channel is the alpha
 static const char* T[]={"Applying settings...","Checking bootloader...","Mounting FAT filesystem...","Loading icons...","Checking I2C bus...","Initializing coprocessor...","Mounting AppFS filesystem...","Initializing clock...","Initializing event handler...","Initializing certificate store...","Initializing radio...","Initializing BadgeLink...","Detecting Add-On boards...","Initializing audio mixer...","Initializing plugins...","Loading memories...","Blowing dust off cartridges...","Waking the ghost...","Bringing the fire back..."};
 f=fopen("texts.raw","wb"); int N=sizeof T/sizeof*T; for(int i=0;i<N;i++){ pax_buf_t c; pax_buf_init(&c,NULL,320,24,PAX_BUF_16_565RGB); pax_background(&c,0xFF000000); pax_draw_text(&c,0xFFFFFFFF,&chakrapetchmedium,16,0,0,T[i]); fwrite(pax_buf_get_pixels(&c),2,320*24,f);} fclose(f); printf("%d\n",N); return 0; }
