// Who plays with whom. Shared by nexpy_8p.c and the PC test (tools/test_heats.sh).
static u8 g_met[8][8];                          // how often two players were in one minigame
static u32 g_last;                              // last split, not to be repeated at once
static s32 bits(u32 v){ s32 n=0; for(;v;v&=v-1) n++; return n; }
// Picks four of the eight players (a bit each) that met least so far, ties at random. `human` = human players, `remotes` = how many remotes
// they have, `solo` = player who must be in (one against three) or -1; without solo the other four play the second heat.
static u32 heatPick(u32 human,s32 remotes,s32 solo,s32 num){
    u32 best=0,real=(1u<<num)-1; s32 low=0x7fffffff,ties=0;
    for(u32 m=0;m<256;m++){
        if(bits(m)!=4||bits(m&human)>remotes||(solo>=0?!(m>>solo&1)||bits(m&real)<4:bits(~m&human&255)>remotes||bits(m&real)<num/2||bits(m&real)>(num+1)/2)) continue;   // empty seats evenly

        s32 h=2*bits(m&human)-bits(human); if(solo<0&&bits(human)>4&&(h>1||h<-1)) continue;      // people evenly: nobody alone among CPU players
        s32 c=m==g_last||m==(~g_last&255)?1000:0; for(s32 i=0;i<8;i++) for(s32 j=i+1;j<8;j++){ s32 a=m>>i&1,b=m>>j&1; if(a==b&&(a||solo<0)) c+=g_met[i][j]; }
        if(c<low){ low=c; ties=0; } if(c==low&&randMod__2npFUi(++ties)==0) best=m; }
    g_last=best; return best; }
// Seats a group: humans on slots 0.. with remote = slot, on their own remote (pad) where it is free, CPU players after them. Counts who met.
static void heatSeat(u32 m,u32 human,const u8 *pad,s32 *slot){
    s32 h=bits(m&human),s; for(s=0;s<4;s++) slot[s]=-1;
    for(s32 i=0;i<8;i++) if((m&human)>>i&1&&pad[i]<h&&(slot[pad[i]]<0||randMod__2npFUi(2))) slot[pad[i]]=i;
    for(s32 i=0;i<8;i++) if(m>>i&1){ for(s=0;s<4&&slot[s]!=i;s++){} if(s<4) continue;
        for(s=human>>i&1?0:h;slot[s]>=0;s++){} slot[s]=i; }
    for(s32 i=0;i<8;i++) for(s32 j=0;j<8;j++) if(i!=j&&m>>i&1&&m>>j&1&&g_met[i][j]<255) g_met[i][j]++; }
