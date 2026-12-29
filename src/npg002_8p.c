// npg002.rpl (Mii Fashion Plaza): five to eight players. Larger lists and changed calls are in npg002_8p.edit.
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef int s32;
extern void *getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(s32,u32); extern s32 fadeCheckEnd__2npFv(void); extern u32 rand__2npFv(void);
extern void *memset(void*,s32,u32);
extern void getPlayerWork__2npFQ2_2np12GW_PLAYER_IDPQ2_2np11PLAYER_WORK(s32,void*); extern s32 getPlayerMgRank__2npFQ2_2np12GW_PLAYER_ID(s32);
extern void setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(s32,s32);
#define GATE(cmd,arg) getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(0x800|(cmd),(u32)(arg))      // see nexpy_8p.c
#define REC 0x2c
#define LIVE(i) ((s32*)((u8*)GATE(1,0)+(i)*REC))
#define R_NPGRANK 7
#ifdef AUTOBOOT
#define TRACE(...) ((void(*)(const char*,...))GATE(6,0))(__VA_ARGS__)
#else
#define TRACE(...) ((void)0)
#endif
#define ID(p) (*(s32*)((u8*)(p)+0x594))
#define VCALL(o,off,type) ((type)*(void**)(*(u8**)(o)+(off)))

// The board's work area has room for four players. A second part in front of it (P = the pointer the game keeps) holds
// P-0x1200 eight player works, P-0x1c0 the turn order, P-0x180 the eight player records.
#define FRONT 0x1200
extern u8 *getWork__Q2_6npg0022gwSFv(void); extern u8 *getPlayerWork__Q2_6npg0022gwSFi(s32);
#define P getWork__Q2_6npg0022gwSFv()
#define COPY(i) ((s32*)(P-0x180+(i)*REC))
#define NUM() (*(s32*)(P+0x820))
#define TURN() (*(s32*)(P+0x81c))
void *area8(s32 rule,u32 size){ return (u8*)getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(rule,size+FRONT)+FRONT; }
static void teams(s32 from,s32 other){ s32 n=NUM(); for(s32 i=from;i<8;i++) setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(i,i>=n?-1:other<0?i:other); }
extern void createPlayerTurnTbl__Q2_6npg0022gwSFv(void);
extern void orig_init__Q2_6npg0022gwSFv(void); extern void orig_load__Q2_6npg0022gwSFv(void);
void hook_init__Q2_6npg0022gwSFv(void){
    orig_init__Q2_6npg0022gwSFv(); memset(P-FRONT,0,FRONT); teams(4,-1);
    for(s32 i=0;i<8;i++){ s32 *w=(s32*)getPlayerWork__Q2_6npg0022gwSFi(i); for(s32 k=5;k<26;k++) w[k]=-1; getPlayerWork__2npFQ2_2np12GW_PLAYER_IDPQ2_2np11PLAYER_WORK(i,COPY(i)); }
    createPlayerTurnTbl__Q2_6npg0022gwSFv();
#ifdef STARTTURN                // board tests: begin with this round
    TURN()=STARTTURN;
#endif
#ifdef SPTS                     // and with these scores
    { static const s32 pts[8]={SPTS}; for(s32 i=0;i<8;i++) ((s32*)getPlayerWork__Q2_6npg0022gwSFi(i))[1]=pts[i]; }
#endif
    TRACE("plaza %d players round %d\n",NUM(),TURN()+1); }
void hook_load__Q2_6npg0022gwSFv(void){
    orig_load__Q2_6npg0022gwSFv(); for(s32 i=0;i<8;i++) for(s32 k=1;k<6;k+=2) LIVE(i)[k]=COPY(i)[k]; }

extern void orig_setTurn5Game__Q2_6npg0022gwSFQ2_2np7GAME_ID(s32); extern void orig_setRivalGame__Q2_6npg0022gwSFQ2_2np12GW_PLAYER_ID(s32); extern s32 orig_setStealGame__Q2_6npg0022gwSFQ2_2np12GW_PLAYER_IDT1(s32,s32);
void hook_setTurn5Game__Q2_6npg0022gwSFQ2_2np7GAME_ID(s32 id){ orig_setTurn5Game__Q2_6npg0022gwSFQ2_2np7GAME_ID(id); teams(4,-1); TRACE("all play, round %d\n",TURN()+1); }
void hook_setRivalGame__Q2_6npg0022gwSFQ2_2np12GW_PLAYER_ID(s32 solo){ orig_setRivalGame__Q2_6npg0022gwSFQ2_2np12GW_PLAYER_ID(solo);
    teams(4,1); if(solo>3) setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(solo,0); TRACE("player %d against rivals\n",solo+1); }
s32 hook_setStealGame__Q2_6npg0022gwSFQ2_2np12GW_PLAYER_IDT1(s32 a,s32 b){
    for(s32 i=4;i<8;i++) setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(i,-1);
    TRACE("duel player %d against %d\n",a+1,b+1); return orig_setStealGame__Q2_6npg0022gwSFQ2_2np12GW_PLAYER_IDT1(a,b); }

// Places on the board: most points first, equal points share a place.
extern u8 *PLAYER_MAN__6npg002Fv(void); extern u8 *getPlayer__Q2_6npg00210CPlayerManCFi(const u8*,s32);
extern s32 getScore__Q2_6npg0027CPlayerCFv(const u8*); extern s32 getRank__Q2_6npg0027CPlayerCFv(const u8*); extern void setRank__Q2_6npg0027CPlayerFQ2_2np7GW_RANK(u8*,s32);
static u8 *player(s32 i){ return getPlayer__Q2_6npg00210CPlayerManCFi(PLAYER_MAN__6npg002Fv(),i); }
static s32 g_rep[4],g_reps;                      // while set: only these four have places (see the lucky draw below)
void hook_boardRankSort__Q2_6npg00210CPlayerManCFv(u8 *man){
    s32 n=NUM(); if(g_reps) return;
    for(s32 i=0;i<n;i++){ u8 *p=getPlayer__Q2_6npg00210CPlayerManCFi(man,i); s32 r=0; for(s32 k=0;k<n;k++) r+=getScore__Q2_6npg0027CPlayerCFv(getPlayer__Q2_6npg00210CPlayerManCFi(man,k))>getScore__Q2_6npg0027CPlayerCFv(p);
        setRank__Q2_6npg0027CPlayerFQ2_2np7GW_RANK(p,r); } }
static void byPlace(s32 *id){                    // all players, best first; sorts the places too
    s32 n=NUM(); hook_boardRankSort__Q2_6npg00210CPlayerManCFv(PLAYER_MAN__6npg002Fv());
    for(s32 i=0;i<n;i++){ s32 p=0,r=getRank__Q2_6npg0027CPlayerCFv(player(i)); for(s32 k=0;k<n;k++){ s32 q=getRank__Q2_6npg0027CPlayerCFv(player(k)); p+=q<r||(q==r&&k<i); } id[p]=i; } }
extern s32 getMassNo__Q2_6npg0027CPlayerCFv(const u8*); extern u8 *MASS_MAN__6npg002Fv(void); extern u8 *getMass__Q2_6npg0028CMassManCFi(u8*,s32); extern u8 *getMassInfo__Q2_6npg0025CMassCFv(u8*);
u8 *hook_getBoardRank4th__Q2_6npg00210CPlayerManCFv(u8 *man){            // last in points; among equals the one least far, then by chance
    s32 id[8],n=NUM(),low=0x7fffffff,ties=0,best=0; byPlace(id); s32 last=getRank__Q2_6npg0027CPlayerCFv(player(id[n-1]));
    for(s32 i=0;i<n;i++){ u8 *p=player(i); if(getRank__Q2_6npg0027CPlayerCFv(p)!=last) continue;
        s32 m=getMassNo__Q2_6npg0027CPlayerCFv(p),d=m?*(s32*)(getMassInfo__Q2_6npg0025CMassCFv(getMass__Q2_6npg0028CMassManCFi(MASS_MAN__6npg002Fv(),m))+0xc):0;
        if(d<low){ low=d; ties=0; } if(d==low&&rand__2npFv()%++ties==0) best=i; }
    return player(best); }
// Lucky draw: the table of chances is for four players. The one who draws and three others spread over the ranking stand for all.
extern u8 *getPlayer__Q2_6npg0026CEventFv(void*); extern void *orig_getChanceTbl__Q2_6npg0029CEvent140Fv(void*);
void *hook_getChanceTbl__Q2_6npg0029CEvent140Fv(void *e){
    s32 n=NUM(),id[8],rel[4],me=ID(getPlayer__Q2_6npg0026CEventFv(e)),in=0; if(n<=4) return orig_getChanceTbl__Q2_6npg0029CEvent140Fv(e);
    byPlace(id); for(s32 k=0;k<4;k++) g_rep[k]=id[k*(n-1)/3];
    s32 at=0; for(s32 i=0;i<n;i++) if(id[i]==me) at=i;
    for(s32 k=0;k<4;k++) in|=g_rep[k]==me; if(!in) g_rep[(at*3+(n-1)/2)/(n-1)]=me;
    for(s32 k=0;k<4;k++){ rel[k]=0; for(s32 j=0;j<4;j++) rel[k]+=getRank__Q2_6npg0027CPlayerCFv(player(g_rep[j]))<getRank__Q2_6npg0027CPlayerCFv(player(g_rep[k])); }
    for(s32 k=0;k<4;k++) setRank__Q2_6npg0027CPlayerFQ2_2np7GW_RANK(player(g_rep[k]),rel[k]);
    g_reps=4; void *t=orig_getChanceTbl__Q2_6npg0029CEvent140Fv(e); g_reps=0; hook_boardRankSort__Q2_6npg00210CPlayerManCFv(PLAYER_MAN__6npg002Fv()); return t; }

// Calls replaced in the game code. The callers were compiled knowing which registers the small function they called leaves alone,
// so everything but r3 is kept.
#define KEEP(name,arg,fn) __asm__(".globl " name "\n" name ": stwu 1,-160(1)\n stw 0,8(1)\n mflr 0\n stw 0,12(1)\n mfcr 0\n stw 0,16(1)\n mfctr 0\n stw 0,20(1)\n stmw 4,32(1)\n " arg "\n bl " fn "\n" \
    " lmw 4,32(1)\n lwz 0,20(1)\n mtctr 0\n lwz 0,16(1)\n mtcrf 255,0\n lwz 0,12(1)\n mtlr 0\n lwz 0,8(1)\n addi 1,1,160\n blr\n")
#define ID3(name,rd,rs) __asm__(".globl " name "\n" name ": lwz " rd ",0x594(" rs ")\n rlwinm " rd "," rd ",0,30,31\n blr\n")     // tables by player number: four
ID3("id3_4_9","4","9"); ID3("id3_0_3","0","3"); ID3("id3_26_3","26","3"); ID3("id3_29_3","29","3");
KEEP("four","","fourC"); s32 fourC(void){ s32 n=NUM(); return n>4?4:n; }
KEEP("repPlayer","","repPlayerC"); u8 *repPlayerC(u8 *man,s32 i){ return getPlayer__Q2_6npg00210CPlayerManCFi(man,g_reps?g_rep[i&3]:i); }
KEEP("wait3","","wait3C"); extern s32 getWaitNum__Q2_6npg0025CMassCFv(void*); s32 wait3C(void *m){ return getWaitNum__Q2_6npg0025CMassCFv(m)&3; }

// Everybody picks clothes at the same time: the window has four cursors, so players 1-4 pick first, then the others.
static s32 g_off,g_picking,g_self;                    // g_self: player number + 1 while a steal window is set up
KEEP("offNum","","offNumC"); s32 offNumC(void){ s32 n=NUM()-g_off; return n>4?4:n; }
KEEP("offPlayer","","offPlayerC"); u8 *offPlayerC(u8 *man,s32 i){ return getPlayer__Q2_6npg00210CPlayerManCFi(man,i+g_off); }
extern void orig_proc_000__Q2_6npg00210CEventShopFv(u8*);
void hook_proc_000__Q2_6npg00210CEventShopFv(u8 *e){
    u32 fn=*(u32*)(e+0x28); if(NUM()<=4){ g_off=0; orig_proc_000__Q2_6npg00210CEventShopFv(e); return; }
    g_picking=1; orig_proc_000__Q2_6npg00210CEventShopFv(e); g_picking=0;
    if(*(u32*)(e+0x28)!=fn){ TRACE("picked by players %d-%d\n",g_off+1,g_off+offNumC()); if(g_off) g_off=0; else { g_off=4; *(u32*)(e+0x28)=fn; *(s32*)(e+0x2c)=0; } } }
static const u32 colour[8]={0x008cffff,0xed3434ff,0x10bd0dff,0xff9c00ff,0x9b3cdcff,0x8c8c96ff,0xff5fb4ff,0x00c3c3ff};      // as in nexpy_8p.c
extern void *getIcon__Q2_6npg0027CPlayerFi(u8*,s32);
extern void setPaneColor__Q2_2np6LayoutFPCcQ2_7NdSys2D12INTCOLOR_IDX7NdColori(void*,const char*,s32,const u32*,s32); extern void setPicturePaneResTexture__Q2_2np6LayoutFPCcP12NdResTexturei(void*,const char*,void*,s32);
extern void orig_setCursorLyt__6npg002FPQ2_2np6Layouti(void*,s32);
void hook_setCursorLyt__6npg002FPQ2_2np6Layouti(void *lyt,s32 i){
    static const char *const cur[3]={"x_cursor_0","x_cursor_1","x_cursor_2"},*const mii[3]={"x_Mii_0_64","x_Mii_1_64","x_Mii_2_64"};
    if(NUM()<=4){ orig_setCursorLyt__6npg002FPQ2_2np6Layouti(lyt,i); return; }
    if(g_self) i=g_self-1; else if(g_picking) i+=g_off;
    if(i>=NUM()) return; u32 c=colour[i];
    for(s32 k=0;k<3;k++){ setPaneColor__Q2_2np6LayoutFPCcQ2_7NdSys2D12INTCOLOR_IDX7NdColori(lyt,cur[k],1,&c,-1); setPicturePaneResTexture__Q2_2np6LayoutFPCcP12NdResTexturei(lyt,mii[k],getIcon__Q2_6npg0027CPlayerFi(player(i),0),1); } }

// Stealing: the window shows the player and three rivals, those with clothes first, by chance.
static u8 *g_rival[4]; static s32 g_panel;
extern u8 *getClothes__Q2_6npg0027CPlayerCFv(u8*); extern s32 getNum__Q2_6npg0028CClothesCFv(u8*); extern void resetStealAll__Q2_6npg0028CClothesFv(u8*);
static s32 rivals(u8 *me,u32 allowed){                      // fills g_rival with up to three rivals and the player, by number; returns how many
    s32 n=NUM(),key[8],k=0; u32 in=1u<<ID(me);
    for(s32 i=0;i<n;i++){ u8 *p=player(i); resetStealAll__Q2_6npg0028CClothesFv(getClothes__Q2_6npg0027CPlayerCFv(p)); key[i]=p==me||!(allowed>>i&1)?-1:(getNum__Q2_6npg0028CClothesCFv(getClothes__Q2_6npg0027CPlayerCFv(p))>0?1<<20:0)+(rand__2npFv()&0xffff); }
    for(s32 t=0;t<3;t++){ s32 b=-1; for(s32 i=0;i<n;i++) if(!(in>>i&1)&&key[i]>=0&&(b<0||key[i]>key[b])) b=i; if(b>=0) in|=1u<<b; }
    for(s32 i=0;i<n;i++) if(in>>i&1) g_rival[k++]=player(i);
    TRACE("steal: player %d sees %d players\n",ID(me)+1,k); return k; }
KEEP("rivalPlayer","","rivalPlayerC"); u8 *rivalPlayerC(u8 *man,s32 i){ return NUM()>4?g_rival[i&3]:getPlayer__Q2_6npg00210CPlayerManCFi(man,i); }
extern void orig_setup__Q2_6npg00219CSelectRivalClothesFPQ2_6npg0027CPlayer(void*,u8*); extern void orig_setupRival__Q2_6npg00219CSelectRivalClothesFPQ2_6npg0027CPlayerP7NdArray(void*,u8*,void*);
void hook_setup__Q2_6npg00219CSelectRivalClothesFPQ2_6npg0027CPlayer(void *w,u8 *me){
    if(NUM()>4){ rivals(me,255); g_self=ID(me)+1; } orig_setup__Q2_6npg00219CSelectRivalClothesFPQ2_6npg0027CPlayer(w,me); g_self=0; }
void hook_setupRival__Q2_6npg00219CSelectRivalClothesFPQ2_6npg0027CPlayerP7NdArray(void *w,u8 *me,void *list){
    if(NUM()>4) g_self=ID(me)+1; g_panel=0; orig_setupRival__Q2_6npg00219CSelectRivalClothesFPQ2_6npg0027CPlayerP7NdArray(w,me,list); g_self=0; }
__asm__(".globl rivalPanel\nrivalPanel: stwu 1,-32(1)\n mflr 0\n stw 0,36(1)\n stw 3,8(1)\n bl rivalPanelC\n mr 26,3\n lwz 3,8(1)\n lwz 0,36(1)\n mtlr 0\n addi 1,1,32\n blr\n");
s32 rivalPanelC(u8 *p){ return NUM()>4?g_panel++&3:ID(p); }  // the four panels, by place in the list instead of by player number

// Prizes after a minigame. With two groups there are two winners, two second places and so on; every one gets the prize for the place in
// the own group, one after the other, best first.
static s32 g_order[8],g_next;
static s32 place(s32 i){ return NUM()>4?(s32)GATE(8,i):getPlayerMgRank__2npFQ2_2np12GW_PLAYER_ID(i); }
s32 prizePlace(s32 i){ s32 p=place(i); return p>3?3:p; }
extern void orig_initPlayer__Q2_6npg0029CEvent301Fv(u8*); extern void orig_proc_000__Q2_6npg0029CEvent301Fv(u8*); extern s32 orig_initSelect__Q2_6npg0029CEvent301Fv(u8*);
void hook_initPlayer__Q2_6npg0029CEvent301Fv(u8 *e){
    s32 n=NUM(),m=0; orig_initPlayer__Q2_6npg0029CEvent301Fv(e); if(n<=4) return;
    for(s32 q=0;q<8;q++) for(s32 i=0;i<n;i++) if(place(i)==q) g_order[m++]=i;
    g_next=0; *(s32*)(e+0x48)=4; *(s32*)(e+0x44)=0;          // the texts are the ones for four players
    for(s32 k=0;k<n;k++) TRACE("prize %d player %d place %d\n",k+1,g_order[k]+1,place(g_order[k])+1); }
void hook_proc_000__Q2_6npg0029CEvent301Fv(u8 *e){
    if(NUM()>4&&*(s32*)(e+0x2c)==0){ if(g_next>=NUM()) *(s32*)(e+0x44)=4; else { *(s32*)(e+0x4c)=g_order[g_next++]; *(s32*)(e+0x44)=0; } }
    orig_proc_000__Q2_6npg0029CEvent301Fv(e); }
extern void removeAll__7NdArrayFv(void*); extern void push__7NdArrayFP8NdObject(void*,void*);
s32 hook_initSelect__Q2_6npg0029CEvent301Fv(u8 *e){
    if(NUM()<=4) return orig_initSelect__Q2_6npg0029CEvent301Fv(e);
    u8 *me=getPlayer__Q2_6npg0026CEventFv(e); void *list=*(void**)(e+0x34); u32 lower=0; s32 any=0;
    for(s32 i=0;i<NUM();i++) if(place(i)>place(ID(me))) lower|=1u<<i;
    removeAll__7NdArrayFv(list); s32 k=rivals(me,lower);
    for(s32 i=0;i<k;i++) if(g_rival[i]!=me){ push__7NdArrayFP8NdObject(list,g_rival[i]); any|=getNum__Q2_6npg0028CClothesCFv(getClothes__Q2_6npg0027CPlayerCFv(g_rival[i]))>0; }
    push__7NdArrayFP8NdObject(list,me); return any; }

// Overview on the TV: four players a page, the pages follow each other.
static s32 g_page,g_pageTime;
KEEP("pageNum","","pageNumC"); s32 pageNumC(void){ s32 n=NUM()-g_page; return n>4?4:n; }
KEEP("pagePlayer","","pagePlayerC"); u8 *pagePlayerC(u8 *man,s32 i){ return getPlayer__Q2_6npg00210CPlayerManCFi(man,i+g_page); }
extern void setDisp__Q2_2np6LayoutFb(void*,s32); extern u8 *getPlayer__Q2_6npg0027CSelectCFv(void*); extern u32 getTrig__Q2_6npg0027CPlayerFv(u8*);
extern void orig_setup__Q2_6npg00214CSelectAllInfoFPQ2_6npg0027CPlayer(u8*,u8*); extern void orig_proc_000__Q2_6npg00214CSelectAllInfoFv(u8*);
static void pageSetup(u8 *w,u8 *p){ if(NUM()>4) for(s32 i=0;i<4;i++) for(s32 o=0x2a2c;o<0x2a5c;o+=16) setDisp__Q2_2np6LayoutFb(*(void**)(w+o+4*i),0); g_pageTime=0; orig_setup__Q2_6npg00214CSelectAllInfoFPQ2_6npg0027CPlayer(w,p); }
void hook_setup__Q2_6npg00214CSelectAllInfoFPQ2_6npg0027CPlayer(u8 *w,u8 *p){ g_page=NUM()>4&&p?ID(p)&4:0; pageSetup(w,p); }
void hook_proc_000__Q2_6npg00214CSelectAllInfoFv(u8 *w){
    if(NUM()>4&&*(s32*)(w+0x2a28)==2&&++g_pageTime>=360&&!(getTrig__Q2_6npg0027CPlayerFv(getPlayer__Q2_6npg0027CSelectCFv(w))&0x400)){
        g_page^=4; pageSetup(w,getPlayer__Q2_6npg0027CSelectCFv(w)); VCALL(w,0xb4,void(*)(void*,s32))(w,0); *(s32*)(w+0x2a28)=1; return; }
    orig_proc_000__Q2_6npg00214CSelectAllInfoFv(w); }

// Where they stand: eight on one square, eight in a row.
extern void orig_getWaitPosition__Q2_6npg0025CMassFif(float,u8*,float*,s32); extern void orig_setEventPosition__Q2_6npg00210CPlayerManFif(float,u8*,s32);
void hook_getWaitPosition__Q2_6npg0025CMassFif(float r,u8 *m,float *out,s32 i){ orig_getWaitPosition__Q2_6npg0025CMassFif(i>3?r*1.6f:r,m,out,i&3); }
void hook_setEventPosition__Q2_6npg00210CPlayerManFif(float gap,u8 *man,s32 mass){ orig_setEventPosition__Q2_6npg00210CPlayerManFif(NUM()>4?gap*3.6f/(NUM()-1):gap,man,mass); }
// Score plates: one column of smaller plates, player 1 on top as in the original.
#define SCORE_SIZE 0.6f
extern void setPosition__Q2_6npg0026CScoreFRC9NdVector3(void*,const float*); extern void setNum__Q2_6npg0026CScoreFi(void*,s32); extern void getSafeArea__Q2_6npg0026CScoreSFv(float*);
extern void setScale__Q2_2np6LayoutFRC9NdVector2(void*,const float*);
extern void orig_setup__Q2_6npg00211CStateScoreFv(u8*);
void hook_setup__Q2_6npg00211CStateScoreFv(u8 *s){
    s32 n=NUM(); if(n<=4){ orig_setup__Q2_6npg00211CStateScoreFv(s); return; }
    float a[3],v[3],z[2]; getSafeArea__Q2_6npg0026CScoreSFv(a); z[0]=z[1]=SCORE_SIZE;
    for(s32 i=0;i<n;i++){ u8 *c=*(u8**)(s+0x64+4*i); v[0]=600.f-a[0]+140.f*(1.f-SCORE_SIZE); v[1]=-(336.f-a[1])-18.f+54.f*i; v[2]=0;
        setScale__Q2_2np6LayoutFRC9NdVector2(*(void**)(c+0x14),z); setScale__Q2_2np6LayoutFRC9NdVector2(*(void**)(c+0x18),z);
        setPosition__Q2_6npg0026CScoreFRC9NdVector3(c,v); setNum__Q2_6npg0026CScoreFi(c,getScore__Q2_6npg0027CPlayerCFv(player(i))); } }

// Charts: four rows. They are made after the four best have moved to player slots 0-3.
static s32 g_best[8],g_wait;
static void best(void){ s32 n=NUM(); byPlace(g_best); for(s32 p=0;p<n;p++){ LIVE(g_best[p])[R_NPGRANK]=p; TRACE("score place %d player %d points %d\n",p+1,g_best[p]+1,getScore__Q2_6npg0027CPlayerCFv(player(g_best[p]))); } }
KEEP("bestPlayer","","bestPlayerC"); u8 *bestPlayerC(u8 *man,s32 i){ return getPlayer__Q2_6npg00210CPlayerManCFi(man,NUM()>4?g_best[i&7]:i); }
extern void orig_proc_080__Q2_6npg0029CEvent170Fv(u8*); extern void orig_proc_030__Q2_6npg0027CResultFv(u8*); extern void orig_setup__Q2_6npg00215CClothesCaptureFv(u8*); extern s32 isEnd__Q2_6npg00215CClothesCaptureCFv(void*);
void hook_proc_080__Q2_6npg0029CEvent170Fv(u8 *e){                               // standings after a fashion check
    if(NUM()>4&&*(s32*)(e+0x2c)==0){ if(!g_wait){ best(); GATE(3,0); g_wait=12; return; } if(--g_wait) return; }
    orig_proc_080__Q2_6npg0029CEvent170Fv(e); }
void hook_setup__Q2_6npg00215CClothesCaptureFv(u8 *c){                           // photos of the outfits: the four best
    orig_setup__Q2_6npg00215CClothesCaptureFv(c); if(NUM()<=4) return;
    best(); *(s32*)(c+0x184)=4; for(s32 i=0;i<NUM();i++){ u8 *p=player(i); VCALL(p,0x14c,void(*)(void*,s32))(p,0); } }
__asm__(".globl photoRow\nphotoRow: stwu 1,-32(1)\n mflr 0\n stw 0,36(1)\n stw 3,8(1)\n stw 5,12(1)\n mr 3,12\n mr 4,31\n bl photoRowC\n mr 4,3\n lwz 3,8(1)\n lwz 5,12(1)\n lwz 0,36(1)\n mtlr 0\n addi 1,1,32\n blr\n");
s32 photoRowC(u8 *p,u8 *c){ return NUM()>4?*(s32*)(c+0x180):ID(p); }
void hook_proc_030__Q2_6npg0027CResultFv(u8 *r){
    if(NUM()>4&&*(s32*)(r+0x1c)==2){
        if(!isEnd__Q2_6npg00215CClothesCaptureCFv(*(void**)(r+0x24))) return;
        if(!g_wait){ GATE(3,0); g_wait=12; return; } if(--g_wait) return; }
    orig_proc_030__Q2_6npg0027CResultFv(r); }
extern void orig_mess_001__Q2_6npg0027CResultFv(void*); extern s32 getBoardRank1stNum__Q2_6npg00210CPlayerManCFv(u8*);
void hook_mess_001__Q2_6npg0027CResultFv(void *r){ if(getBoardRank1stNum__Q2_6npg00210CPlayerManCFv(PLAYER_MAN__6npg002Fv())<5) orig_mess_001__Q2_6npg0027CResultFv(r); }   // no text for five or more winners
