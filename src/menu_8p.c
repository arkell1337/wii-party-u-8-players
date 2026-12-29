// Eight players from the menu, appended to menu.rpl. For a supported board the "how many players" screen has eight buttons. With 5 to 8 people the
// game's Mii screens run for players 1-4 and then once more for the others (empty places become CPUs).
typedef unsigned int u32; typedef unsigned char u8; typedef int s32;
extern s32 setPlayerOrder__2npFQ2_2np12GW_PLAYER_IDQ2_2np8GW_ORDER(s32,s32);
#define MENU8(cmd,v) setPlayerOrder__2npFQ2_2np12GW_PLAYER_IDQ2_2np8GW_ORDER(0x200|(cmd),(s32)(v))       // menu8() in nexpy_8p.c
enum{STAGE,RESET,STORE,STARTGAME,SET_TOTAL,TOTAL,BUTTONS8,BUTTONS4,BUTTONS7};
extern s32 getCallMainRule__Q2_4menu8DataMenuSFv(void);
extern void setEntryPlayerNum__Q2_4menu8DataMenuSFUiT1(u32,u32), updateNpPlayerWork__Q2_4menu8DataMenuSFv(void), setPhase__Q2_4menu7SeqBaseFUi(u8*,u32);
extern void setLastMiiID__Q2_4menu8DataMenuSFQ2_2np12GW_PLAYER_IDUi(s32,u32); extern void *getStaticTypeinfo__Q2_4menu9SeqSelMiiSFv(void);
#define PHASE_CHANGE 3
#define NO_MII 0xfffdffff
static s32 supported(s32 rule){ return rule==0x12||rule==7||(rule>=0&&rule<=2); }      // Highway Rollers, The Balldozer, GamePad Island, Mii Fashion Plaza, Teammate Madness
static s32 noCom(s32 rule){ return rule==0; }                   // GamePad Island: two people at least, no CPU players
static s32 g_skip;                                              // buttons left out at the beginning: 1 = "1 player"
static u32 g_mii[4]; static s32 g_eight,g_nav,g_clear;          // the first group's Miis, for the way back; the count screen shows eight buttons
// Players 1-4 are ready ("Next"): keep them and let players 5-8 choose.
extern void orig_update_callRpl__Q2_4menu6SeqMiiFv(u8*);
void hook_update_callRpl__Q2_4menu6SeqMiiFv(u8 *m){
    s32 total=MENU8(TOTAL,0);
    if(supported(getCallMainRule__Q2_4menu8DataMenuSFv())){
        if(m[5]==0&&total>4&&MENU8(STAGE,0)==0){ MENU8(STORE,0);
            for(s32 i=0;i<4;i++){ g_mii[i]=((u32*)(m+0x58))[i]; setLastMiiID__Q2_4menu8DataMenuSFQ2_2np12GW_PLAYER_IDUi(i,NO_MII); }
            setEntryPlayerNum__Q2_4menu8DataMenuSFUiT1(total-4,noCom(getCallMainRule__Q2_4menu8DataMenuSFv())?total-4:4); updateNpPlayerWork__Q2_4menu8DataMenuSFv(); g_clear=1;
            *(void**)(m+0x88)=getStaticTypeinfo__Q2_4menu9SeqSelMiiSFv(); setPhase__Q2_4menu7SeqBaseFUi(m,PHASE_CHANGE); return; }
        if(m[5]==7) MENU8(STARTGAME,noCom(getCallMainRule__Q2_4menu8DataMenuSFv())); }
    orig_update_callRpl__Q2_4menu6SeqMiiFv(m); }
extern void orig_startSeq__Q2_4menu6SeqMiiFv(u8*);
void hook_startSeq__Q2_4menu6SeqMiiFv(u8 *m){                   // CPUs of the second group must not take over the Miis of the first
    if(g_clear) for(s32 i=0;i<4;i++) ((u32*)(m+0x58))[i]=NO_MII;
    g_clear=0; orig_startSeq__Q2_4menu6SeqMiiFv(m); }
// The big button after the Miis: type 0 = "Start", 1 = "Next".
extern void orig_setType__Q2_4menu11LytStartBtnFQ3_4menu11LytStartBtn4TYPE(void*,s32);
void hook_setType__Q2_4menu11LytStartBtnFQ3_4menu11LytStartBtn4TYPE(void *l,s32 t){
    orig_setType__Q2_4menu11LytStartBtnFQ3_4menu11LytStartBtn4TYPE(l,MENU8(TOTAL,0)>4&&MENU8(STAGE,0)==0?1:t); }
// The player count is asked, for the first time or after "back": start over, but remember the Miis of players 1-4.
extern void orig_update_entryNum__Q2_4menu8SeqEntryFv(u8*);
void hook_update_entryNum__Q2_4menu8SeqEntryFv(u8 *e){
    if(e[5]==0){ if(MENU8(STAGE,0)==1) for(s32 i=0;i<4;i++) setLastMiiID__Q2_4menu8DataMenuSFQ2_2np12GW_PLAYER_IDUi(i,g_mii[i]);
        g_clear=0; MENU8(RESET,0); }
    orig_update_entryNum__Q2_4menu8SeqEntryFv(e); }
// The buttons. Panel 0-7 = 1-8 players, 8 = back; without the first button all move up by one.
extern void orig_setEntry__Q2_4menu11LytEntryNumFQ2_4menu9ENTRY_NUM(u32*,s32); extern void *getText__Q2_2np6LayoutFPCc(void*,const char*); extern void setMessLabel__Q2_2np10LayoutTextFPCc(void*,const char*);
static const u8 place[4][3]={{1,1,3},{3,0,3},{1,2,4},{3,1,4}};  // 5-8: set and button of the layout, the number it shows in the original
void hook_setEntry__Q2_4menu11LytEntryNumFQ2_4menu9ENTRY_NUM(u32 *l,s32 e){
    s32 rule=getCallMainRule__Q2_4menu8DataMenuSFv(); g_eight=e<2&&supported(rule); g_skip=g_eight&&noCom(rule); if(g_eight) e=0;      // set 0: 1-4 players, 1: 2-4
    orig_setEntry__Q2_4menu11LytEntryNumFQ2_4menu9ENTRY_NUM(l,e);
    g_nav=0; MENU8(g_eight?g_skip?BUTTONS7:BUTTONS8:BUTTONS4,l);
    for(s32 i=0;i<4;i++){ char p[]="x_text0_0",a[]="menu_btn_persons_00",b[]="w8_n0"; p[6]='0'+place[i][0]; p[8]='0'+place[i][1]; a[18]='0'+place[i][2]; b[4]='5'+i;
        void *x=getText__Q2_2np6LayoutFPCc(l,p); if(x) setMessLabel__Q2_2np10LayoutTextFPCc(x,g_eight?b:a); } }
// The game plays its fade in, fade out ... only for the set it shows.
#define ALLSETS(f) extern void orig_##f##__Q2_4menu11LytEntryNumFv(u32*); void hook_##f##__Q2_4menu11LytEntryNumFv(u32 *l){ \
    u32 e=l[0x20/4]; orig_##f##__Q2_4menu11LytEntryNumFv(l); if(g_eight){ l[0x20/4]=1; orig_##f##__Q2_4menu11LytEntryNumFv(l); l[0x20/4]=3; orig_##f##__Q2_4menu11LytEntryNumFv(l); l[0x20/4]=e; } }
ALLSETS(onAnimIn) ALLSETS(onAnimBackIn) ALLSETS(onAnimNormal) ALLSETS(onAnimOut) ALLSETS(onAnimBackOut)
s32 hook_getPanelCount__Q2_4menu11LytEntryNumFv(u32 *l){ return g_eight?8-g_skip:l[0x24/4]; }
extern void *orig_createPanel__Q2_4menu11LytEntryNumFUi(u32*,u32);
void *hook_createPanel__Q2_4menu11LytEntryNumFUi(u32 *l,u32 i){
    if(g_eight){ i+=g_skip; g_nav=1; }
    if(!g_eight||i<4) return orig_createPanel__Q2_4menu11LytEntryNumFUi(l,i);
    u32 e=l[0x20/4]; l[0x20/4]=place[i&3][0]; void *p=orig_createPanel__Q2_4menu11LytEntryNumFUi(l,place[i&3][1]); l[0x20/4]=e; return p; }
s32 hook_getEntryNumFromPanel__Q2_4menu11LytEntryNumFUi(u32 *l,u32 i){
    if(!g_eight) return l[0x28/4+i];
    i+=g_skip; MENU8(SET_TOTAL,i+1); return i<4?i+1:4; }
// D-pad: two columns. An entry is 24 bytes: panel, ..., then the numbers of the neighbours left, right, up, down.
typedef struct{ u32 x; u8 *first,*last; } Vec;
extern void orig___CPR134__setPanelEntries__Q2_4menu7TaskDpdFRCQ2_3std88vector__tm__74_Q2_J20J13tagPanelEntryQ2_3std41allocator__tm__24_Q2_J20JJ68Ji(void*,Vec*,s32);
void hook___CPR134__setPanelEntries__Q2_4menu7TaskDpdFRCQ2_3std88vector__tm__74_Q2_J20J13tagPanelEntryQ2_3std41allocator__tm__24_Q2_J20JJ68Ji(void *t,Vec *v,s32 back){
    if(g_nav&&v->last-v->first==(9-g_skip)*24) for(s32 i=g_skip;i<9;i++){ signed char *d=(signed char*)v->first+24*(i-g_skip)+20; s32 left=i>3?i-4:-1,up=(i&3)?i-1:-1;
        if(i==8){ d[0]=d[1]=d[3]=-1; d[2]=3-g_skip; continue; }
        d[0]=left<g_skip?-1:left-g_skip; d[1]=i<4?i+4-g_skip:-1; d[2]=up<g_skip?-1:up-g_skip; d[3]=((i&3)<3?i+1:8)-g_skip; }
    g_nav=0; orig___CPR134__setPanelEntries__Q2_4menu7TaskDpdFRCQ2_3std88vector__tm__74_Q2_J20J13tagPanelEntryQ2_3std41allocator__tm__24_Q2_J20JJ68Ji(t,v,back); }
// "1 to 4 players" becomes "1 to 8": the info window and the board list use a copy of the digit picture that has an 8 as its fourth digit.
extern void setPanePosition__Q2_2np6LayoutFPCcRC9NdVector3(void*,const char*,const float*); extern void setPaneTexMap__Q2_2np6LayoutFPCcT1i(void*,const char*,const char*,s32);
extern void orig_setMainRule__Q2_4menu11LytMainRuleFQ2_2np11GW_MAINRULEfb(void*,s32,float,s32);
void hook_setMainRule__Q2_4menu11LytMainRuleFQ2_2np11GW_MAINRULEfb(void *l,s32 rule,float f,s32 b){
    orig_setMainRule__Q2_4menu11LytMainRuleFQ2_2np11GW_MAINRULEfb(l,rule,f,b);
    static const float next[3]={335,-279,0}; setPanePosition__Q2_2np6LayoutFPCcRC9NdVector3(l,"x_start",next);       // the button grows under the pointer and then stuck out of the window (378)
    setPaneTexMap__Q2_2np6LayoutFPCcT1i(l,"x_playernum_0_1",supported(rule)?"w8_info":"num_player^t.bflim",0); }
extern void *orig___ct__Q2_4menu14LytSelMainRuleFQ2_4menu11PARTY_STYLE(void*,s32);
void *hook___ct__Q2_4menu14LytSelMainRuleFQ2_4menu11PARTY_STYLE(void *l,s32 style){
    l=orig___ct__Q2_4menu14LytSelMainRuleFQ2_4menu11PARTY_STYLE(l,style); char p[]="num_player_00";
    if(l&&style==0) for(s32 i=0;i<10;i++){ p[12]='0'+i; setPaneTexMap__Q2_2np6LayoutFPCcT1i(l,p,"w8_list",0); }      // the five TV boards: all ten digits, each language numbers them differently and only the 4 looks different
    return l; }
