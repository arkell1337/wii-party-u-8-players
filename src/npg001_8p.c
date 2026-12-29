// npg001.rpl (GamePad Island): five to eight players. Larger lists and changed calls are in npg001_8p.edit.
typedef unsigned char u8; typedef unsigned int u32; typedef int s32;
extern void *getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(s32,u32); extern s32 fadeCheckEnd__2npFv(void); extern u32 randMod__2npFUi(u32);
extern void *memcpy(void*,const void*,u32); extern void *memset(void*,s32,u32);
extern void getPlayerWork__2npFQ2_2np12GW_PLAYER_IDPQ2_2np11PLAYER_WORK(s32,void*); extern void setPlayerWork__2npFQ2_2np12GW_PLAYER_IDPQ2_2np11PLAYER_WORK(s32,const void*);
extern s32 getPlayerMgRank__2npFQ2_2np12GW_PLAYER_ID(s32); extern void setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(s32,s32);
#define GATE(cmd,arg) getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(0x800|(cmd),(u32)(arg))      // see nexpy_8p.c
#define REC 0x2c
#define LIVE(i) ((s32*)((u8*)GATE(1,0)+(i)*REC))
#define R_NPGRANK 7
#ifdef AUTOBOOT
#define TRACE(...) ((void(*)(const char*,...))GATE(6,0))(__VA_ARGS__)
#else
#define TRACE(...) ((void)0)
#endif

// The board's work area has room for four players. A second part in front of it (P = the pointer the game keeps) holds
// P-0x1040 eight player works, P-0x1a0 the turn order, P-0x180 the eight player records.
#define FRONT 0x1040
extern u8 *getWork__Q2_6npg0012gwSFv(void); extern u8 *getPlayerWork__Q2_6npg0012gwSFi(s32);
#define P getWork__Q2_6npg0012gwSFv()
#define TURN ((s32*)(P-0x1a0))
#define COPY(i) (P-0x180+(i)*REC)
#define NUM() (*(s32*)(P+0x75c))
void *area8(s32 rule,u32 size){ return (u8*)getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(rule,size+FRONT)+FRONT; }
extern void orig_init__Q2_6npg0012gwSFv(void); extern void orig_load__Q2_6npg0012gwSFv(void);
void hook_init__Q2_6npg0012gwSFv(void){
    orig_init__Q2_6npg0012gwSFv(); s32 n=NUM(); memset(P-FRONT,0,FRONT);
    for(s32 i=0;i<8;i++){ s32 *w=(s32*)getPlayerWork__Q2_6npg0012gwSFi(i); w[9]=-1; w[14]=0; w[15]=-1;
        if(i>3) setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(i,i<n?i:-1);
        getPlayerWork__2npFQ2_2np12GW_PLAYER_IDPQ2_2np11PLAYER_WORK(i,COPY(i)); }
#ifdef STARTSQ                  // board tests: begin near this square
    for(s32 i=0;i<n;i++) *(s32*)getPlayerWork__Q2_6npg0012gwSFi(i)=STARTSQ-i;
#endif
}
void hook_load__Q2_6npg0012gwSFv(void){
    orig_load__Q2_6npg0012gwSFv();
    for(s32 i=0;i<8;i++){ ((s32*)COPY(i))[6]=getPlayerMgRank__2npFQ2_2np12GW_PLAYER_ID(i); setPlayerWork__2npFQ2_2np12GW_PLAYER_IDPQ2_2np11PLAYER_WORK(i,COPY(i)); } }

extern u8 *PLAYER_MAN__6npg001Fv(void); extern u8 *getPlayer__Q2_6npg00110CPlayerManCFi(const u8*,s32); extern s32 getRestMass__Q2_6npg0017CPlayerCFv(const u8*);
static s32 rest(s32 i){ return getRestMass__Q2_6npg0017CPlayerCFv(getPlayer__Q2_6npg00110CPlayerManCFi(PLAYER_MAN__6npg001Fv(),i)); }
// Player numbers sorted by key, small first, equal ones by number.
static void sorted(const s32 *key,s32 n,s32 *id){ for(s32 i=0;i<n;i++){ s32 p=0; for(s32 k=0;k<n;k++) p+=key[k]<key[i]||(key[k]==key[i]&&k<i); id[p]=i; } }
static void byRest(s32 n,s32 *key,s32 *id){ for(s32 i=0;i<n;i++) key[i]=rest(i); sorted(key,n,id); }

// Turn order: farthest from the goal first, or by place in the minigame.
void hook_createPlayerTurnTbl__Q2_6npg0012gwSFb(s32 minigame){
    s32 n=NUM(),key[8]; for(s32 i=0;i<n;i++) key[i]=minigame?getPlayerMgRank__2npFQ2_2np12GW_PLAYER_ID(i):-rest(i);
    sorted(key,n,TURN); for(s32 i=0;i<n;i++) TRACE("turn %d player %d key %d\n",i+1,TURN[i]+1,key[TURN[i]]); }
extern void orig_setTurnGame__Q2_6npg0012gwSFQ2_2np7GAME_ID(s32); extern void orig_setMassGame__Q2_6npg0012gwSFQ2_2np12GW_PLAYER_ID(s32);
void hook_setTurnGame__Q2_6npg0012gwSFQ2_2np7GAME_ID(s32 id){ s32 n=NUM(); orig_setTurnGame__Q2_6npg0012gwSFQ2_2np7GAME_ID(id);
    for(s32 i=4;i<8;i++){ setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(i,i<n?i:-1); *(s32*)(getPlayerWork__Q2_6npg0012gwSFi(i)+0x1d0)=1; } }
void hook_setMassGame__Q2_6npg0012gwSFQ2_2np12GW_PLAYER_ID(s32 solo){ s32 n=NUM(); orig_setMassGame__Q2_6npg0012gwSFQ2_2np12GW_PLAYER_ID(solo);
    for(s32 i=4;i<8;i++) setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(i,i>=n?-1:i==solo?0:1); }

// Places on the board. The special dice and the roulettes know four places: with more players two share one.
extern void setDiceRank__Q2_6npg0017CPlayerFQ2_2np7GW_RANK(u8*,s32); extern s32 chkFlg__Q2_6npg0012gwSFi(s32); extern void setMoveRank__Q2_6npg0017CPlayerFQ2_2np7GW_RANK(u8*,s32);
extern void setRank__Q2_6npg0017CPlayerFQ2_2np7GW_RANK(u8*,s32); extern void removeAll__7NdArrayFv(void*); extern void push__7NdArrayFP8NdObject(void*,void*);
extern void orig_diceRankSort__Q2_6npg00110CPlayerManFv(u8*); extern void orig_setMoveRank__Q2_6npg00110CPlayerManFv(u8*);
void hook_diceRankSort__Q2_6npg00110CPlayerManFv(u8 *man){
    s32 n=NUM(),key[8],id[8],q=0; if(n<=4){ orig_diceRankSort__Q2_6npg00110CPlayerManFv(man); return; }
    if(chkFlg__Q2_6npg0012gwSFi(10)) return;
    byRest(n,key,id); s32 level=key[id[0]]==key[id[n-1]];
    for(s32 p=0;p<n;p++){ if(p&&key[id[p]]!=key[id[p-1]]) q=p; setDiceRank__Q2_6npg0017CPlayerFQ2_2np7GW_RANK(getPlayer__Q2_6npg00110CPlayerManCFi(man,id[p]),level?0:3-q*4/n); } }
void hook_massRankSort__Q2_6npg00110CPlayerManFv(u8 *man){
    s32 n=NUM(),key[8],id[8],q=0; void *list=*(void**)(man+0x28); removeAll__7NdArrayFv(list); byRest(n,key,id);
    for(s32 p=0;p<n;p++){ u8 *pl=getPlayer__Q2_6npg00110CPlayerManCFi(man,id[p]); if(p&&key[id[p]]!=key[id[p-1]]) q=p;
        setRank__Q2_6npg0017CPlayerFQ2_2np7GW_RANK(pl,n>4?q*4/n:q); push__7NdArrayFP8NdObject(list,pl); } }
void hook_setMoveRank__Q2_6npg00110CPlayerManFv(u8 *man){                        // minigame for the number of spaces: 5 3 2 1
    s32 n=NUM(); if(n<=4){ orig_setMoveRank__Q2_6npg00110CPlayerManFv(man); return; }
    for(s32 i=0;i<n;i++) setMoveRank__Q2_6npg0017CPlayerFQ2_2np7GW_RANK(getPlayer__Q2_6npg00110CPlayerManCFi(man,i),getPlayerMgRank__2npFQ2_2np12GW_PLAYER_ID(i)>>1); }
u8 *hook_getDiceRandPlayer__Q2_6npg00110CPlayerManCFPQ2_6npg0017CPlayer(u8 *man,u8 *not){
    s32 n=NUM(); if(n<2) return 0; for(s32 i=randMod__2npFUi(n);;i=(i+1)%n){ u8 *p=getPlayer__Q2_6npg00110CPlayerManCFi(man,i); if(p!=not) return p; } }

// Calls replaced in the game code. The callers were compiled knowing which registers the small function they called leaves alone,
// so everything but r3 is kept.
#define KEEP(name,arg,fn) __asm__(".globl " name "\n" name ": stwu 1,-160(1)\n stw 0,8(1)\n mflr 0\n stw 0,12(1)\n mfcr 0\n stw 0,16(1)\n mfctr 0\n stw 0,20(1)\n stmw 4,32(1)\n " arg "\n bl " fn "\n" \
    " lmw 4,32(1)\n lwz 0,20(1)\n mtctr 0\n lwz 0,16(1)\n mtcrf 255,0\n lwz 0,12(1)\n mtlr 0\n lwz 0,8(1)\n addi 1,1,160\n blr\n")
KEEP("num4","","num4c"); s32 num4c(void){ s32 n=NUM(); return n>4?4:n; }
extern s32 getNo__Q2_2np8Player3DCFv(const void*); s32 getNo3(const void *p){ return getNo__Q2_2np8Player3DCFv(p)&3; }        // tables by player colour: four
KEEP("scenePlayer","mr 5,29","scenePlayerC");                                 // waiting scene: the player of the turn and three others
extern u8 *getPlayer__Q2_6npg0017CSelectCFv(void*);
u8 *scenePlayerC(u8 *man,s32 i,void *ui){
    s32 n=NUM(),c=0; if(n<=4) return getPlayer__Q2_6npg00110CPlayerManCFi(man,i);
    u8 *cur=getPlayer__Q2_6npg0017CSelectCFv(ui); for(s32 k=0;k<n;k++) if(getPlayer__Q2_6npg00110CPlayerManCFi(man,k)==cur) c=k;
    return getPlayer__Q2_6npg00110CPlayerManCFi(man,(c+i)%n); }
extern void setPaneTexMap__Q2_2np6LayoutFPCcT1i(void*,const char*,const char*,s32);
void miniMark(void *lyt,const char *pane,const char *tex,s32 z){                // marks on the small map; the loop's own name list has four
    static const char *const t[8]={"mark1p^l.bflim","mark2p^l.bflim","mark3p^l.bflim","mark4p^l.bflim","mark5p^l.bflim","mark6p^l.bflim","mark7p^l.bflim","mark8p^l.bflim"};
    static s32 k; (void)tex; setPaneTexMap__Q2_2np6LayoutFPCcT1i(lyt,pane,t[k++&7],z); }

// The explorer suit is loaded again when its shine is switched on or off. The game's list has four colours, suits 5-8 come from tools/make_shirts.py.
extern s32 sprintf(char*,const char*,...);
KEEP("suitName","mr 6,30","suitNameC");
void suitNameC(char *b,const char *f,const char *c,void *pl){ s32 i=getNo__Q2_2np8Player3DCFv(pl); char t[2]={'1'+i,0}; sprintf(b,f,i>3?t:c); }

// Rope bridge: the event is a duel of exactly two, one of them the player of the turn. If more are on the bridge, one other is taken by chance.
extern s32 orig_checkBridgeEvent__Q2_6npg0019CEvent105Fv(u8*); extern u8 *getPlayer__Q2_6npg0016CEventFv(void*); extern void *at__7NdArrayFUi(void*,u32);
s32 hook_checkBridgeEvent__Q2_6npg0019CEvent105Fv(u8 *e){
    s32 go=orig_checkBridgeEvent__Q2_6npg0019CEvent105Fv(e),c=0,me=0; if(!go||NUM()<=4) return go;
    void *list=*(void**)(e+0x3c),*o[8]; u8 *cur=getPlayer__Q2_6npg0016CEventFv(e); s32 n=*(s32*)((u8*)list+8);
    for(s32 i=0;i<n;i++){ void *p=at__7NdArrayFUi(list,i); if(p==cur) me=1; else if(c<8) o[c++]=p; }
    if(!me||!c) return 0;
    if(n>2){ void *p=o[randMod__2npFUi(c)]; removeAll__7NdArrayFv(list); push__7NdArrayFP8NdObject(list,cur); push__7NdArrayFP8NdObject(list,p); TRACE("bridge: %d players, two chosen\n",n); }
    return 1; }

// Roulettes: four players on the wheel. The one who spins and three others, by chance, in the order of their places.
static u8 *g_wheel[4]; static s32 g_wheelN;
extern u8 *getGamePlayer__Q2_6npg0018CDice201Fv(void*); extern void setDispPane__Q2_2np6LayoutFPCcb(void*,const char*,s32);
extern void orig_dice_initialize__Q2_6npg0018CDice201Fv(u8*); extern void orig_dice_initialize__Q2_6npg0018CDice202Fv(u8*);
#define RANK(p) (*(s32*)(*(u8**)((p)+0x550)+0x18))
void hook_dice_initialize__Q2_6npg0018CDice201Fv(u8 *d){
    s32 n=NUM(),in[8]={0},key[8],id[8],keep[4],m=0; u8 *man=PLAYER_MAN__6npg001Fv(),*cur=getGamePlayer__Q2_6npg0018CDice201Fv(d);
    if(n<=4){ g_wheelN=0; orig_dice_initialize__Q2_6npg0018CDice201Fv(d); return; }
    for(s32 i=0;i<n;i++) if(getPlayer__Q2_6npg00110CPlayerManCFi(man,i)==cur) in[i]=1;
    for(s32 k=0;k<3;){ s32 i=randMod__2npFUi(n); if(!in[i]){ in[i]=1; k++; } }
    byRest(n,key,id); s32 q=0,last=0;
    for(s32 p=0;p<n;p++) if(in[id[p]]&&m<4){ if(m&&key[id[p]]!=last) q=m; last=key[id[p]]; g_wheel[m]=getPlayer__Q2_6npg00110CPlayerManCFi(man,id[p]); keep[m]=RANK(g_wheel[m]); RANK(g_wheel[m])=q; m++; }
    g_wheelN=4; TRACE("wheel for player %d: %d %d %d %d\n",getNo__Q2_2np8Player3DCFv(cur)+1,getNo__Q2_2np8Player3DCFv(g_wheel[0])+1,getNo__Q2_2np8Player3DCFv(g_wheel[1])+1,getNo__Q2_2np8Player3DCFv(g_wheel[2])+1,getNo__Q2_2np8Player3DCFv(g_wheel[3])+1);
    orig_dice_initialize__Q2_6npg0018CDice201Fv(d);
    for(s32 i=0;i<4;i++) RANK(g_wheel[i])=keep[i];
    static const char *const pane[4]={"x_rank4_1","x_rank4_2","x_rank4_3","x_rank4_4"};       // the place pictures end at 4th
    for(s32 i=0;i<4;i++) setDispPane__Q2_2np6LayoutFPCcb(*(void**)(d+0x84),pane[i],0); }
extern s32 orig_getPlayerNum__Q2_6npg0018CDice201Fv(void*); extern u8 *orig_getPlayer__Q2_6npg0018CDice201Fi(void*,s32);
s32 wheelNum(void *d){ return g_wheelN?g_wheelN:orig_getPlayerNum__Q2_6npg0018CDice201Fv(d); }
u8 *wheelPlayer(void *d,s32 i){ return g_wheelN?(u32)i<4?g_wheel[i]:0:orig_getPlayer__Q2_6npg0018CDice201Fi(d,i); }
KEEP("hook_getPlayerNum__Q2_6npg0018CDice201Fv","","wheelNum"); KEEP("hook_getPlayer__Q2_6npg0018CDice201Fi","","wheelPlayer");
extern u8 *orig___ct__Q2_6npg00116RotRoulettePanelFfQ3_6npg0018CDice2018PaneKindiQ2_2np12GW_PLAYER_ID(float,u8*,s32,s32,s32);
u8 *hook___ct__Q2_6npg00116RotRoulettePanelFfQ3_6npg0018CDice2018PaneKindiQ2_2np12GW_PLAYER_ID(float a,u8 *p,s32 kind,s32 sel,s32 id){
    s32 many=id>3&&id<8; p=orig___ct__Q2_6npg00116RotRoulettePanelFfQ3_6npg0018CDice2018PaneKindiQ2_2np12GW_PLAYER_ID(a,p,kind,sel,many?id&3:id);
    if(p&&many) *(s32*)(p+0x4b0)=*(s32*)(p+0x4b4)=id; return p; }

// Final chart: four rows. The chart is made once the screen is dark, after the four best have moved to player slots 0-3.
static s32 g_best[8],g_wait;
KEEP("bestPlayer","","bestPlayerC"); u8 *bestPlayerC(u8 *man,s32 i){ return getPlayer__Q2_6npg00110CPlayerManCFi(man,NUM()>4?g_best[i&7]:i); }
KEEP("bestWork","","bestWorkC"); u8 *bestWorkC(s32 i){ return getPlayerWork__Q2_6npg0012gwSFi(NUM()>4?g_best[i&7]:i); }
extern void orig_createNpg001Result__Q2_6npg0017CResultFv(u8*); extern void orig_proc_010__Q2_6npg0017CResultFv(u8*);
void hook_createNpg001Result__Q2_6npg0017CResultFv(u8 *r){ if(NUM()<=4) orig_createNpg001Result__Q2_6npg0017CResultFv(r); }
void hook_proc_010__Q2_6npg0017CResultFv(u8 *r){
    if(NUM()>4&&*(s32*)(r+0x1c)==1){
        if(!*(void**)(r+0x24)){
            if(!fadeCheckEnd__2npFv()) return;
            s32 n=NUM(),key[8]; byRest(n,key,g_best);
            for(s32 p=0;p<n;p++){ LIVE(g_best[p])[R_NPGRANK]=p; TRACE("score place %d player %d spaces left %d\n",p+1,g_best[p]+1,key[g_best[p]]); }
            GATE(3,0); orig_createNpg001Result__Q2_6npg0017CResultFv(r); g_wait=12; return; }
        if(g_wait&&--g_wait) return; }
    orig_proc_010__Q2_6npg0017CResultFv(r); }

#ifdef TOUCH                    // board tests: nobody turns the GamePad, so a die ends by itself after two seconds
extern void orig_sequence_gamemain__Q2_6npg0019CDiceBaseFv(u8*); extern void setResultDice__Q2_6npg0019CDiceBaseFi(u8*,s32);
void hook_sequence_gamemain__Q2_6npg0019CDiceBaseFv(u8 *d){
    static u8 *last; static s32 t; if(d!=last||*(s32*)(d+0x30)==0) t=0; last=d; *(s32*)(d+0x30)=1;
    if(++t>=120&&*(s32*)(d+0x20)<0x12){ s32 r=*(s32*)(d+0x20)>=0x10?randMod__2npFUi(2):1+randMod__2npFUi(6);
#ifdef DIE
        r=*(s32*)(d+0x20)>=0x10?1:DIE;
#endif
        TRACE("die %d player %d: %d\n",*(s32*)(d+0x20),getNo__Q2_2np8Player3DCFv(getGamePlayer__Q2_6npg0018CDice201Fv(d))+1,r); t=0; setResultDice__Q2_6npg0019CDiceBaseFi(d,r); return; }
    orig_sequence_gamemain__Q2_6npg0019CDiceBaseFv(d); }
extern void orig_updateArrowFlick__Q2_6npg0018CDice201Fv(u8*); extern void orig_updateArrowFlick__Q2_6npg0018CDice202Fv(u8*);
static void flick(u8 *a){ static s32 t; if(++t>=90){ t=0; float v=4+randMod__2npFUi(12); for(s32 i=0;i<4;i++) ((float*)(a+4))[i]=v*i; *(s32*)a=3; *(s32*)(a+0x3c)=1; *(s32*)(a+0x30)=1; TRACE("wheel is spun\n"); } }
void hook_updateArrowFlick__Q2_6npg0018CDice201Fv(u8 *d){ flick(d+0xac); orig_updateArrowFlick__Q2_6npg0018CDice201Fv(d); }      // the wheels: a finger swipe after a second and a half
void hook_updateArrowFlick__Q2_6npg0018CDice202Fv(u8 *d){ flick(d+0xa4); orig_updateArrowFlick__Q2_6npg0018CDice202Fv(d); }
extern void orig_proc_000__Q2_6npg0019CEvent202Fv(u8*); extern void *STATUS_MAN__6npg001Fv(void); extern void blackOutTV__Q2_6npg00110CStatusManFbf(void*,s32,float); extern void blackOutMV__Q2_6npg00110CStatusManFf(void*,float);
void hook_proc_000__Q2_6npg0019CEvent202Fv(u8 *e){              // the "Start" button of the guide
    static s32 t; if(*(s32*)(e+0x2c)!=8) t=0; else if(++t==60){ s32 k=*(s32*)(e+0x40); if(k<2) blackOutTV__Q2_6npg00110CStatusManFbf(STATUS_MAN__6npg001Fv(),0,.3f); else if(k==2) blackOutMV__Q2_6npg00110CStatusManFf(STATUS_MAN__6npg001Fv(),.3f); *(s32*)(e+0x2c)=9; }
    orig_proc_000__Q2_6npg0019CEvent202Fv(e); }
#endif
