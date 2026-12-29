#!/bin/bash
# test_heats.sh : plays many games' worth of groups on the PC; checks the seating rules and shows how evenly players meet
cd "$(dirname "$0")/.."; T=$(mktemp -d); cat > $T/t.c <<'C'
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned int u32; typedef unsigned char u8; typedef int s32;
static u32 randMod__2npFUi(u32 n){ return rand()%n; }
#include "heats.h"
int main(void){ long bad=0,n=0; int worst=0; double same=0;
  for(int h1=0;h1<=4;h1++) for(int h2=0;h2<=4;h2++){ u8 pad[8]; u32 human=0; int R=h1>h2?h1:h2;
    for(int i=0;i<8;i++){ pad[i]=i&3; if((i&3)<(i<4?h1:h2)) human|=1u<<i; }
    int minAll=99,maxAll=0;
    for(int g=0;g<2000;g++){ memset(g_met,0,sizeof g_met); u32 last=0;
      for(int r=0;r<10;r++){ int solo=g%4==3&&r%4==2?rand()%8:-1; u32 m=heatPick(human,R,solo,8); s32 sl[2][4]; heatSeat(m,human,pad,sl[0]); if(solo<0) heatSeat(~m&255,human,pad,sl[1]);
        u32 seen=0; int k=solo<0?2:1;
        for(int a=0;a<k;a++){ int cpu=0; for(int s=0;s<4;s++){ int p=sl[a][s]; if(p<0||p>7||(seen>>p&1)) bad++; else seen|=1u<<p; int hu=human>>p&1; if(hu&&(cpu||s>=R)) bad++; if(!hu) cpu=1; } }
        if(solo>=0&&!(seen>>solo&1)) bad++; if(solo<0&&seen!=255) bad++; if(solo<0){ if(last&&(m==last||m==(~last&255))) same++; last=m; } n++; }
      if(g%4!=3){ int lo=99,hi=0; for(int i=0;i<8;i++) for(int j=i+1;j<8;j++){ int v=g_met[i][j]; if((i&3)>=(i<4?h1:h2)&&(j&3)>=(j<4?h1:h2)) continue;      // two CPU players: no matter
        if(v<lo) lo=v; if(v>hi) hi=v; } if(lo<minAll) minAll=lo; if(hi>maxAll) maxAll=hi; } }
    if((h1==4&&(h2==4||h2==2||h2==0))||(h1==3&&h2==3)||(h1==2&&h2==2)) printf("humans %d+%d: after 10 minigames two players (at least one a person) met %d to %d times\n",h1,h2,minAll,maxAll); }
  for(int num=5;num<8;num++){ u32 human=(1u<<num)-1; u8 pad[8]; int lo=99,hi=0; for(int i=0;i<8;i++) pad[i]=i&3;      // boards without CPU players: empty seats
    for(int g=0;g<2000;g++){ memset(g_met,0,sizeof g_met); int play[8]={0};
      for(int r=0;r<10;r++){ int solo=r%4==2?rand()%num:-1; u32 m=heatPick(human,4,solo,num); s32 sl[2][4]; heatSeat(m,human,pad,sl[0]); if(solo<0) heatSeat(~m&255,human,pad,sl[1]);
        int a=bits(m&human),b=num-a; if(bits(m)!=4||(solo<0?a-b>1||b-a>1:a!=4||!(m>>solo&1))) bad++;
        u32 seen=0; for(int k=0;k<(solo<0?2:1);k++) for(int s=0;s<4;s++){ int p=sl[k][s]; if(p<0||p>7||(seen>>p&1)) bad++; else seen|=1u<<p; } n++; }
      for(int i=0;i<num;i++) for(int j=i+1;j<num;j++){ int v=g_met[i][j]; if(v<lo) lo=v; if(v>hi) hi=v; } }
    printf("%d people, no CPU players: after 10 minigames any two met %d to %d times\n",num,lo,hi); }
  printf("%ld minigames, rule breaks %ld, same split twice in a row %.0f\n",n,bad,same); return bad!=0; }
C
gcc -O2 -w -Isrc -o $T/t $T/t.c && $T/t; R=$?; rm -r "$T"; exit $R
