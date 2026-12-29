// npg009.rpl (The Balldozer): five to eight players. The scene keeps its lists in enlarged tails, see npg009_8p.edit.
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef int s32; typedef struct{ float x,y,z; } V3;
extern void *getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(s32,u32); extern s32 getMgPlayerNum__2npFv(void); extern s32 fadeCheckEnd__2npFv(void);
extern void *memcpy(void*,const void*,u32);
#define GATE(cmd,arg) getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(0x800|(cmd),(u32)(arg))      // see nexpy_8p.c
#define REC 0x2c
#define LIVE(i) ((s32*)((u8*)GATE(1,0)+(i)*REC))
#define MANY() ((s32)GATE(2,0))
#define R_MGRANK 6
#define R_NPGRANK 7
#ifdef AUTOBOOT
#define TRACE(...) ((void(*)(const char*,...))GATE(6,0))(__VA_ARGS__)
#else
#define TRACE(...) ((void)0)
#endif
#define STEP(s) (*(s32*)((s)+0x234))
#define WORK(s) (*(u8**)((s)+0x340))
#define SCORE(w) ((short*)((w)+0xda0))                    // new places in the work area: score, balls in (count, per round, kinds), jackpots
#define W_COUNT 0xdb0
#define W_ROUND 0xdb8
#define W_JACK 0xde0
#define W_KIND 0xe10

// Tables by place, by number of players, by number of winners. Filled in when the board is set up.
s32 ball_tab[8]; const char *count_tab[8]; const char *order_tab[9]; const char *start_tab[9]; const char *win_tab[9]; s32 wincam_tab[9];
__asm__(".globl order_end\n.set order_end,order_tab+32\n.globl start_end\n.set start_end,start_tab+32\n");
static void tables(s32 n){
    static const char *const cn[2][8]={{"npg009_tv_ballcount_00_a","npg009_tv_ballcount_00_b","npg009_tv_ballcount_00_c","npg009_tv_ballcount_00_d",0,0,0,0},{"w8_b0","w8_b1","w8_b2","w8_b3","w8_b4","w8_b5","w8_b6","w8_b7"}};
    static const char *const od[9]={"w8_order","w8_order","w8_order","w8_order","npg009_order_4p","npg009_order_3p","npg009_order_2p",0,0};
    static const char *const st[9]={"w8_s","w8_s","w8_s","w8_s","npg009_startminigame_4p","npg009_startminigame_3p","npg009_startminigame_2p",0,0};
    static const char *const wn[9]={"npg009_p4_win","npg009_p1_win","npg009_p2_win","npg009_p3_win","w8_v4","w8_v5","w8_v6","w8_v7","w8_v8"};
    for(s32 i=0;i<8;i++){ s32 b=4-(n>4?i/2:i); ball_tab[i]=b>0?b:1; count_tab[i]=cn[n>4][i]; }
    for(s32 i=0;i<9;i++){ order_tab[i]=od[i]; start_tab[i]=st[i]; win_tab[i]=wn[i]; wincam_tab[i]=i>=1&&i<=3?0x11+i:0x15; } }

// Players by score, ties by number.
static void ranking(const short *sc,s32 n,s32 *id){ for(s32 i=0;i<n;i++){ s32 p=0; for(s32 k=0;k<n;k++) p+=sc[k]>sc[i]||(sc[k]==sc[i]&&k<i); id[p]=i; } }

extern void orig_setUp__11SceneNPG009Fv(u8*);
void hook_setUp__11SceneNPG009Fv(u8 *s){
    s32 n=getMgPlayerNum__2npFv(); tables(n);
    if(n>4&&s[0x270]){ s32 r[8];                              // back from the minigame: the order needs different places for all
        for(s32 i=0;i<n;i++) r[i]=LIVE(i)[R_MGRANK];
        for(s32 i=0;i<n;i++){ s32 p=0; for(s32 k=0;k<n;k++) p+=r[k]<r[i]||(r[k]==r[i]&&k<i); LIVE(i)[R_MGRANK]=p; } }
    s32 first=!s[0x270]; orig_setUp__11SceneNPG009Fv(s); (void)first;
#ifdef FROMROUND                                               // board tests: begin at this round (4 = last) with some points
    if(first){ static const short pts[8]={SPTS}; WORK(s)[0x88]=FROMROUND; for(s32 i=0;i<n;i++) SCORE(WORK(s))[i]=pts[i]; }
#endif
}

// Places on the stage: the original has marks for four.
extern void orig_getPlayerPos__Q2_6npg0092BGSFUi(V3*,s32); extern void orig_getWinnerPos__Q2_6npg0092BGSFUiT1(V3*,u32,u32);
void hook_getPlayerPos__Q2_6npg0092BGSFUi(V3 *o,s32 i){
    s32 n=getMgPlayerNum__2npFv(); if(n<=4){ orig_getPlayerPos__Q2_6npg0092BGSFUi(o,i); return; }
    float t=(float)(2*i-(n-1))/(float)(n-1),a=t<0?-t:t; o->x=t*450.0f; o->y=-199; o->z=420.0f-260.0f*a*a; }
void hook_getWinnerPos__Q2_6npg0092BGSFUiT1(V3 *o,u32 i,u32 n){
    if(n<=4){ orig_getWinnerPos__Q2_6npg0092BGSFUiT1(o,i,n); return; }
    o->x=((float)i-(float)(n-1)*0.5f)*(800.0f/(float)n); o->y=-199; o->z=650; }
// Balls exist in four player colours (kinds 2-5).
extern void *orig_generate__Q2_6npg0095PrizeSFUi9NdVector3b(u32,V3*,s32);
void *hook_generate__Q2_6npg0095PrizeSFUi9NdVector3b(u32 kind,V3 *p,s32 e){ return orig_generate__Q2_6npg0095PrizeSFUi9NdVector3b(kind>5&&kind<10?kind-4:kind,p,e); }
extern void orig_setNextPlayer__Q2_6npg0092BGSFUi(u32); void hook_setNextPlayer__Q2_6npg0092BGSFUi(u32 id){ orig_setNextPlayer__Q2_6npg0092BGSFUi(id&3); }

// Standings before the last round: the script handles four players, so it gets the four best as if they were players 0-3.
static s32 g_map,g_top[8]; extern u8 *orig_getPlayer__Q2_6npg0096PlayerSFUi(u32);
u8 *hook_getPlayer__Q2_6npg0096PlayerSFUi(u32 i){ return i<8?orig_getPlayer__Q2_6npg0096PlayerSFUi(g_map&&i<4?(u32)g_top[i]:i):0; }
extern void _setPosition__Q2_6npg0096PlayerF9NdVector3(u8*,V3*);      // the others leave the stage meanwhile
extern void orig_turnTelopControl__11SceneNPG009Fv(u8*);
void hook_turnTelopControl__11SceneNPG009Fv(u8 *s){
    s32 st=STEP(s); if(!MANY()||(st!=5&&st!=6)){ if(st==8) GATE(5,0); orig_turnTelopControl__11SceneNPG009Fv(s); return; }
    short *sc=SCORE(WORK(s)),keep[8]; s32 n=getMgPlayerNum__2npFv(); ranking(sc,n,g_top); memcpy(keep,sc,sizeof keep);
    GATE(5,sc[g_top[0]]==sc[g_top[3]]&&sc[g_top[0]]!=sc[g_top[n-1]]);
    for(s32 i=0;i<4;i++) sc[i]=keep[g_top[i]];
    g_map=1; GATE(4,4); orig_turnTelopControl__11SceneNPG009Fv(s); GATE(4,0); g_map=0; memcpy(sc,keep,sizeof keep);
    if(st==5&&STEP(s)==6) for(s32 i=4;i<n;i++){ V3 away={0,-9000,0}; _setPosition__Q2_6npg0096PlayerF9NdVector3(hook_getPlayer__Q2_6npg0096PlayerSFUi(g_top[i]),&away); } }

// Final chart: four rows. The four best move to slots 0-3 and the chart is prepared again with their faces.
extern void orig_resultControl__11SceneNPG009Fv(u8*); extern void __CPR73__setup__Q2_2np16TaskNpg009ResultFRCQ3_2npJ13J13tagSetupInfo2(void*,const s32*);
static s32 g_wait;
static void rows(u8 *a,u32 size){ u8 t[400]; for(s32 i=0;i<4;i++) memcpy(t+i*size,a+g_top[i]*size,size); memcpy(a,t,4*size); }
void hook_resultControl__11SceneNPG009Fv(u8 *s){
    if(STEP(s)==8&&!g_wait&&MANY()){
        if(!fadeCheckEnd__2npFv()) return;
        u8 *w=WORK(s); s32 n=getMgPlayerNum__2npFv(); static const s32 clean[1]={0x80}; ranking(SCORE(w),n,g_top);
        for(s32 i=0;i<n;i++) LIVE(g_top[i])[R_NPGRANK]=i;
        for(s32 i=0;i<n;i++) TRACE("score place %d player %d points %d\n",i+1,g_top[i]+1,SCORE(w)[g_top[i]]);
        rows(w+0xda0,2); rows(w+W_COUNT,1); rows(w+W_ROUND,5); rows(w+W_JACK,5); rows(w+W_KIND,100);
        GATE(3,0); __CPR73__setup__Q2_2np16TaskNpg009ResultFRCQ3_2npJ13J13tagSetupInfo2(*(void**)(s+0x39c),clean); g_wait=14; return; }
    static const s32 info[1]={5}; if(g_wait==9) __CPR73__setup__Q2_2np16TaskNpg009ResultFRCQ3_2npJ13J13tagSetupInfo2(*(void**)(s+0x39c),info);
    if(g_wait&&--g_wait) return;
    orig_resultControl__11SceneNPG009Fv(s); }
#ifdef LASTONLY                                               // board tests: only the last in the order shoots
extern void orig_ballCountAnnounceControl__11SceneNPG009Fv(u8*);
void hook_ballCountAnnounceControl__11SceneNPG009Fv(u8 *s){ if(!STEP(s)) *(s32*)(s+0x240)=getMgPlayerNum__2npFv()-1; orig_ballCountAnnounceControl__11SceneNPG009Fv(s); }
#endif
