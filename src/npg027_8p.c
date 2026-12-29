// 8-player Highway Rollers, appended to npg027.rpl. Array moves are in gen_edits.py; this file is the logic.
typedef unsigned int u32; typedef unsigned char u8; typedef int s32; typedef struct{float x,y,z;}V3;
#define NUM(b)   (*(s32*)((u8*)(b)+0xe20))       // BuilderMega: number of players
#define ORDER    0x1900
extern void *getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(s32,u32);
extern s32 isNPGWorkArea__2npFQ2_2np11GW_MAINRULE(s32);
extern s32 getMotionID__Q2_2np9TaskModelFv(void*);
extern void setMotion__Q2_2np9TaskModelFibN22(void*,s32,s32,s32,s32);
extern void *PLAYER_MAN__6npg027Fv(void);
extern u8 *getPlayer__Q2_6npg0279PlayerManFi(void*,s32);
extern s32 getNum__Q2_6npg0279PlayerManCFv(void*);

const float mass_offset[8][2]={{-10,-10},{10,-10},{-10,10},{10,10},{0,-14},{0,14},{-14,0},{14,0}};
const char *const mark_texture[8]={"mark1p^l.bflim","mark2p^l.bflim","mark3p^l.bflim","mark4p^l.bflim",
                                   "mark1p^l.bflim","mark2p^l.bflim","mark3p^l.bflim","mark4p^l.bflim"};

#define FOUR2(a) a "1p^q.bflim",a "2p^q.bflim",a "3p^q.bflim",a "4p^q.bflim",a "1p^q.bflim",a "2p^q.bflim",a "3p^q.bflim",a "4p^q.bflim"
const char *const ufo_frame_b[8]={FOUR2("miibaseb_")}, *const ufo_frame[8]={FOUR2("miibase_")};

extern void orig_init__Q2_6npg02710GlobalDataFv(u8*);
void hook_init__Q2_6npg02710GlobalDataFv(u8 *g){            // g = BuilderMega+0xda0
    s32 *t=(s32*)(g-0xda0+ORDER); orig_init__Q2_6npg02710GlobalDataFv(g);
    for(s32 i=0;i<(0x25e0-ORDER)/4;i++) t[i]=0;
    for(s32 i=0;i<8;i++) t[i]=i;
}
// Start line: two rows of four, second row further back and shifted into the gaps.
static void place(u8 *p,s32 i,s32 n){
    s32 front=(n+1)/2, row=i>=front, k=row?i-front:i, c=row?n-front:front;
    float x=((float)k-(float)(c-1)*0.5f)*15.0f+(row?7.5f:0.0f), z=row?-118.0f:-100.0f, a=-x*0.76f;
    V3 *v=(V3*)(p+0x578),*d=(V3*)(p+0x584),*pos=(V3*)(p+0x14),*rot=(V3*)(p+0x20);
    v->x=x; v->y=0; v->z=z; d->x=d->y=d->z=0; pos->x=x; pos->y=0.2f; pos->z=z; rot->x=0; rot->y=a; rot->z=0;
}
static void placeAll(s32 n){ if(n>4) for(s32 i=0;i<n;i++) place(getPlayer__Q2_6npg0279PlayerManFi(PLAYER_MAN__6npg027Fv(),i),i,n); }
extern void orig_setAllPlayerOpeningPosition__Q2_6npg02711BuilderMegaFv(void*);
void hook_setAllPlayerOpeningPosition__Q2_6npg02711BuilderMegaFv(void *b){ orig_setAllPlayerOpeningPosition__Q2_6npg02711BuilderMegaFv(b); placeAll(NUM(b)); }
extern void orig_initMassPosition__Q2_6npg0279PlayerManFPQ2_6npg02710PlayerInfo(void*,void*);
void hook_initMassPosition__Q2_6npg0279PlayerManFPQ2_6npg02710PlayerInfo(void *m,void *p){ orig_initMassPosition__Q2_6npg0279PlayerManFPQ2_6npg02710PlayerInfo(m,p); placeAll(getNum__Q2_6npg0279PlayerManCFv(m)); }

// The board module is unloaded during a minigame. The original save keeps 5 players' poses, so players 5-8 go in the enlarged tail.
#define RULE 0x12
#define HIST(b,i) ((s32*)((b)+0x1960+(i)*0x190))          // squares after each round for the chart at the end, 100 rounds per player
#define AREA 0x2500                                       // size of the work area, also in gen_edits.py (Save, Load)
typedef struct{ s32 num; s32 tab[24]; struct{V3 v,d,r; s32 motion;} p[4]; short hist[8][100]; } Ext;   // tab = order, square, dice
_Static_assert(0x1704+sizeof(Ext)<=AREA,"work area too small");
extern void orig_Save__Q2_6npg02711BuilderMegaFv(u8*); extern void orig_Load__Q2_6npg02711BuilderMegaFv(u8*);
void hook_Save__Q2_6npg02711BuilderMegaFv(u8 *b){
    s32 n=NUM(b); if(n>4) NUM(b)=4; orig_Save__Q2_6npg02711BuilderMegaFv(b); NUM(b)=n;
    Ext *e=(Ext*)((u8*)getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(RULE,AREA)+0x1704);
    e->num=n; for(s32 i=0;i<24;i++) e->tab[i]=((s32*)(b+ORDER))[i];
    for(s32 i=0;i<8;i++) for(s32 k=0;k<100;k++) e->hist[i][k]=HIST(b,i)[k];
    for(s32 i=4;i<n;i++){ u8 *p=getPlayer__Q2_6npg0279PlayerManFi(PLAYER_MAN__6npg027Fv(),i);
        e->p[i-4].v=*(V3*)(p+0x578); e->p[i-4].d=*(V3*)(p+0x584); e->p[i-4].r=*(V3*)(p+0x20); e->p[i-4].motion=getMotionID__Q2_2np9TaskModelFv(p); }
}
void hook_Load__Q2_6npg02711BuilderMegaFv(u8 *b){
    s32 saved=isNPGWorkArea__2npFQ2_2np11GW_MAINRULE(RULE); orig_Load__Q2_6npg02711BuilderMegaFv(b); if(!saved) return;
    Ext *e=(Ext*)((u8*)getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(RULE,AREA)+0x1704);
    NUM(b)=e->num; for(s32 i=0;i<24;i++) ((s32*)(b+ORDER))[i]=e->tab[i];
    for(s32 i=0;i<8;i++) for(s32 k=0;k<100;k++) HIST(b,i)[k]=e->hist[i][k];
#ifdef AUTOBOOT          // the history as it came back, one line per round
    extern void cs_printf__Q2_2np2dbFPCce(const char*,...);
    for(s32 k=0;k<100;k++) if(HIST(b,0)[k]|HIST(b,1)[k]) cs_printf__Q2_2np2dbFPCce("history %d: %d %d %d %d %d %d %d %d\n",k,HIST(b,0)[k],HIST(b,1)[k],HIST(b,2)[k],HIST(b,3)[k],HIST(b,4)[k],HIST(b,5)[k],HIST(b,6)[k],HIST(b,7)[k]);
#endif
#ifdef START            // board tests: skip ahead
    for(s32 i=0;i<e->num;i++) if(!((s32*)(b+ORDER))[8+i]) ((s32*)(b+ORDER))[8+i]=START+i;
#endif
    for(s32 i=4;i<e->num;i++){ u8 *p=getPlayer__Q2_6npg0279PlayerManFi(PLAYER_MAN__6npg027Fv(),i); V3 *q=(V3*)(p+0x14),v=e->p[i-4].v,d=e->p[i-4].d;
        *(V3*)(p+0x578)=v; *(V3*)(p+0x584)=d; *(V3*)(p+0x20)=e->p[i-4].r; q->x=v.x+d.x; q->y=v.y+d.y+0.2f; q->z=v.z+d.z;
        setMotion__Q2_2np9TaskModelFibN22(p,e->p[i-4].motion,1,0,0); }
}

// Two players share each place (the two heats), so turn 1-2 is "first place, 10 dice", 3-4 second, and so on. Called in place of a
// "lwz rX,turn(r29)"; only rX, r0, r12 and cr0 change.
__asm__(".globl place_r9\nplace_r9: lwz 9,0xe24(29)\n lwz 12,0xe20(29)\n cmpwi 12,4\n blelr\n srawi 9,9,1\n blr\n"
        ".globl place_r27\nplace_r27: lwz 27,0xe24(29)\n lwz 12,0xe20(29)\n cmpwi 12,4\n blelr\n srawi 27,27,1\n blr\n");
// Message labels by number of players or names.
const char *const order_label[9]={0,0,"npg027_010_for2","npg027_010_for3","npg027_010_for4","w8_order","w8_order","w8_order","w8_order"};
const char *const last_label[9]={0,"npg027_021_for1","npg027_021_for2","npg027_021_for3","w8_021_4","w8_021_5","w8_021_6","w8_021_7","w8_021_8"};
const char *const move_label[9]={0,"npg027_022_for1","npg027_022_for2","npg027_022_for3","w8_022_4","w8_022_5","w8_022_6","w8_022_7","w8_022_8"};

// Launching a minigame. Id -2 comes from the "win and move on" event (see gen_edits.py) and asks for ranks per heat.
extern s32 getNpgPlayMiniGameID__2npFQ2_2np9GW_MGTYPE(s32); extern void setMgID__2npFQ2_2np7GAME_ID(s32); extern void setMgJudgeType__2npFQ2_2np14GW_MGJUDGETYPE(s32);
extern void setPlayerNum__2npFi(s32); extern void setPlayerOrder__2npFQ2_2np12GW_PLAYER_IDQ2_2np8GW_ORDER(s32,s32); extern void setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(s32,s32);
extern void *NDGS_RPLMODULE__Fv(void); extern void callRPL__14NdSysRPLModuleFPCciUi(void*,const char*,s32,u32);
void hook_callMiniGame__Q2_6npg02711BuilderMegaFQ2_2np7GAME_ID(u8 *b,s32 id){
    s32 n=NUM(b),event=id==-2, slots=n>4?8:5; if(id<0) id=getNpgPlayMiniGameID__2npFQ2_2np9GW_MGTYPE(1);
    setMgID__2npFQ2_2np7GAME_ID(id); *(s32*)(b+0xe1c)=id; setMgJudgeType__2npFQ2_2np14GW_MGJUDGETYPE(0); setPlayerNum__2npFi(n);
    for(s32 i=0;i<slots;i++){ setPlayerOrder__2npFQ2_2np12GW_PLAYER_IDQ2_2np8GW_ORDER(i,i); setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(i,i<n&&(i<4||n>4)?i:-1); }
    callRPL__14NdSysRPLModuleFPCciUi(NDGS_RPLMODULE__Fv(),"nmginst",event?0x38:0,0);
}
// One against three: the loop in the original covers five players.
extern void orig_call1vs3Game__Q2_6npg02711BuilderMegaFi(u8*,s32);
void hook_call1vs3Game__Q2_6npg02711BuilderMegaFi(u8 *b,s32 solo){
    for(s32 i=5;i<8;i++) setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(i,i<NUM(b)?i!=solo:-1);
    orig_call1vs3Game__Q2_6npg02711BuilderMegaFi(b,solo); }

// Final results: put squares and the per-round history in finishing order and go on with the best four (see seatTop in nexpy_8p.c).
extern s32 orig_async_Result__Q2_6npg02711BuilderMegaFv(u8*);
s32 hook_async_Result__Q2_6npg02711BuilderMegaFv(u8 *b){
    s32 n=NUM(b), *sq=(s32*)(b+ORDER+0x20), *ord=(s32*)(b+ORDER), at[8], val[8], i,j,k;
    if(n>4){ for(i=0;i<n;i++) at[i]=ord[i]&7;                                  // equal squares: earlier in the turn order wins
        for(i=1;i<n;i++) for(j=i;j>0&&sq[at[j]]>sq[at[j-1]];j--){ k=at[j]; at[j]=at[j-1]; at[j-1]=k; }
        for(i=0;i<n;i++){ setPlayerOrder__2npFQ2_2np12GW_PLAYER_IDQ2_2np8GW_ORDER(0x100|at[i],i); val[i]=sq[at[i]]; }
        for(i=0;i<n;i++) sq[i]=val[i];
        for(k=0;k<100;k++){ for(i=0;i<n;i++) val[i]=HIST(b,at[i])[k]; for(i=0;i<n;i++) HIST(b,i)[k]=val[i]; }
        NUM(b)=4; }
    return orig_async_Result__Q2_6npg02711BuilderMegaFv(b);
}

#ifdef AUTOBOOT   // test builds: log each change of step, turn, squares and dice
extern void cs_printf__Q2_2np2dbFPCce(const char*,...);
extern void orig_update__Q2_6npg02711BuilderMegaFv(u8*);
void hook_update__Q2_6npg02711BuilderMegaFv(u8 *b){
    static u32 step,sum,t; u32 fn=*(u32*)(b+0xd5c)-(u32)orig_update__Q2_6npg02711BuilderMegaFv, s=*(s32*)(b+0xe24); s32 *q=(s32*)(b+ORDER+0x20),*d=(s32*)(b+ORDER+0x40);
    for(s32 i=0;i<16;i++) s=s*31+(u32)q[i];
    t++; if(t%3000==0) cs_printf__Q2_2np2dbFPCce("t%u\n",t);
    if(fn!=step||s!=sum){ step=fn; sum=s;
        cs_printf__Q2_2np2dbFPCce("t%u step %08x idx %d n%d turn %d sq %d %d %d %d %d %d %d %d dice %d %d %d %d %d %d %d %d\n",t,*(u32*)(b+0xd5c),*(short*)(b+0xd5a),NUM(b),*(s32*)(b+0xe24),q[0],q[1],q[2],q[3],q[4],q[5],q[6],q[7],d[0],d[1],d[2],d[3],d[4],d[5],d[6],d[7]); }
    orig_update__Q2_6npg02711BuilderMegaFv(b);
}
#ifdef EVENTS       // the square a player lands on gets the next event type, so every event comes up
extern s32 orig_async_MassEvent__Q2_6npg02711BuilderMegaFv(u8*); extern void *MASS_MAN__6npg027Fv(void); extern u8 *getMass__Q2_6npg0277MassManFi(void*,s32);
extern s32 getCurrentPlayerMassNo__Q2_6npg02710GlobalDataFv(void*);
s32 hook_async_MassEvent__Q2_6npg02711BuilderMegaFv(u8 *b){
    static s32 ev; s32 d=*(s32*)(b+0xd54)+1;
    if(*(s32*)(b+0x14+d*0xd4)==0){ u8 *m=getMass__Q2_6npg0277MassManFi(MASS_MAN__6npg027Fv(),getCurrentPlayerMassNo__Q2_6npg02710GlobalDataFv(b+0xda0));
        if(!ev) ev=EVENTS; cs_printf__Q2_2np2dbFPCce("event type %d (square had %d)\n",ev,*(s32*)(m+0x2c)); *(s32*)(m+0x2c)=ev; if(++ev>14) ev=3; }
    return orig_async_MassEvent__Q2_6npg02711BuilderMegaFv(b); }
#endif
s32 hook_isPadPlayerSwing__Q2_6npg02711BuilderMegaFi(void *b,s32 i){ static u32 n; return ++n%20==0; }
s32 hook_isPadPlayerAcc__Q2_6npg02711BuilderMegaFi(void *b,s32 i){ return 1; }
#endif
