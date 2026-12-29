// npg003.rpl (Teammate Madness): five to eight players at two tables that take turns. The seats and the scores are kept in nexpy_8p.c
// ("Teammate Madness"); here the board only learns how to start in the middle of a game and to hand over after a round.
typedef unsigned int u32; typedef unsigned char u8; typedef int s32;
extern void *getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(s32,u32); extern s32 isNPGWorkArea__2npFQ2_2np11GW_MAINRULE(s32);
#define TABLE(c) ((s32)getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(0x809,(c)))      // see tableCmd
#define F(p,off) (*(s32*)((u8*)(p)+(off)))
#define O(p,off) (*(u8**)((u8*)(p)+(off)))
#define NEWCARDS 1
#define RESULTS 2

// A new game: seat the first table before the scene asks who plays.
extern void *orig___ct__11SceneNPG003FPCc(void*,const char*);
void *hook___ct__11SceneNPG003FPCc(void *s,const char *n){ if(!isNPGWorkArea__2npFQ2_2np11GW_MAINRULE(2)) TABLE(0); return orig___ct__11SceneNPG003FPCc(s,n); }

// The scene loads: with a work area the board believes it comes back from a minigame. After a change of tables it gets new cards or shows the results.
static s32 g_start,g_results,g_done;
extern void orig_playBGM__Q2_6npg0038SoundMgrFQ3_6npg0038SoundMgr3BGM(void*,s32);
void hook_playBGM__Q2_6npg0038SoundMgrFQ3_6npg0038SoundMgr3BGM(void *m,s32 id){      // 5 = music of the exchange, in round 1 it follows later
    if(g_start&&id==5&&(g_start==RESULTS||!TABLE(6))) return; orig_playBGM__Q2_6npg0038SoundMgrFQ3_6npg0038SoundMgr3BGM(m,id); }
extern void gameInit__Q2_6npg0036MiiMgrFv(void*); extern void changeUpdate__Q2_6npg0036MiiMgrFv(void*); extern void playerGameInit__Q2_6npg0039PlayerMgrFv(void*);
extern void setAction__Q2_6npg00310TaskPlayerFiT1(void*,s32,s32); extern void setFilterActive__Q2_6npg0036MapMgrF3b32(void*,const s32*);
extern u8 *orig___ct__Q2_6npg0037GameMgrFv(u8*);
u8 *hook___ct__Q2_6npg0037GameMgrFv(u8 *g){
    g_start=isNPGWorkArea__2npFQ2_2np11GW_MAINRULE(2)?TABLE(1):0; g_results=g_start==RESULTS; g_done=0;
    s32 start=g_start; g=orig___ct__Q2_6npg0037GameMgrFv(g); g_start=0; if(!g||!start) return g;
    u8 *all=O(g,0x20); F(g,0x70)=0;
    if(start==NEWCARDS){                       // as between two rounds of the original
        gameInit__Q2_6npg0036MiiMgrFv(O(g,0x1c)); for(s32 i=0;i<4;i++) setAction__Q2_6npg00310TaskPlayerFiT1(O(all,4+4*i),1,0);
        playerGameInit__Q2_6npg0039PlayerMgrFv(all); changeUpdate__Q2_6npg0036MiiMgrFv(O(g,0x1c)); F(g,0x6c)=2; }
    else { static const s32 on=1; u8 *w=getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(2,0xd24);      // the hands of the last round and their value are there
        for(s32 i=0;i<4;i++) F(O(all,4+4*i),0x578)=F(w,0x634+0x210*i+4*F(g,0x7c));
        setFilterActive__Q2_6npg0036MapMgrF3b32(O(g,0x18),&on); F(g,0x6c)=6; }
    return g; }

// Remotes change hands: nothing moves meanwhile.
extern void orig_update__Q2_6npg0037GameMgrFv(u8*);
void hook_update__Q2_6npg0037GameMgrFv(u8 *g){
#ifdef COMLATER                 // board tests: the person in seat 1 only closes the texts, a computer player trades
    ((u8*)getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(0x801,0))[8]=F(g,0x6c)==3&&F(g,0x70)==0x18;
#endif
#ifdef WATCH                    // board tests: where the current player is, every 60 frames
    { static s32 t; extern s32 getCom__Q2_2np8Player3DCFv(void*); extern float *getPosition__Q2_2np14TaskCursorBaseCFv(void*); u8 *p=O(g,0x24); if(p&&++t%60==0){ float *c=getPosition__Q2_2np14TaskCursorBaseCFv(O(p,0x5d4)),*d=(float*)(p+0x7cc);
        ((void(*)(const char*,...))getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(0x806,0))("now %d/%d player %d com %d state %d/%d think %d cursor %d at %d %d to %d %d\n",F(g,0x6c),F(g,0x70),F(p,0x548)+1,getCom__Q2_2np8Player3DCFv(p),F(p,0x558),F(p,0x55c),F(p,0x7b4),F(p,0x7b8),(s32)c[0],(s32)c[1],(s32)d[0],(s32)d[1]); } }
#endif
    if(!TABLE(5)) orig_update__Q2_6npg0037GameMgrFv(g); }

// End of a round: instead of dealing again (or showing the results) the scene stores everything and leaves as if for a minigame; nexpy_8p.c sends it back
// with the other table.
static void done(u8 *g,s32 last){ if(g_done) return; g_done=1; F(g,0x80)=0; F(g,0xd4)=1; TABLE(last?3:2); }
extern s32 fadeCheckEndTV__2npFv(void);
extern void orig_updateRoundResult__Q2_6npg0037GameMgrFv(u8*); extern void orig_updateGameResult__Q2_6npg0037GameMgrFv(u8*);
void hook_updateRoundResult__Q2_6npg0037GameMgrFv(u8 *g){
    if(F(g,0x70)==5&&TABLE(4)){ if(fadeCheckEndTV__2npFv()) done(g,0); return; }
    orig_updateRoundResult__Q2_6npg0037GameMgrFv(g); }
void hook_updateGameResult__Q2_6npg0037GameMgrFv(u8 *g){
    if(!g_results&&TABLE(4)){ done(g,1); return; }
    orig_updateGameResult__Q2_6npg0037GameMgrFv(g); }
