// 8-player core, appended to nexpy.rpx. Game functions are called by their own (mangled) symbol names.
typedef unsigned int u32; typedef unsigned char u8; typedef int s32;
#define REC 0x2c
extern u8 *instance__Q2_2np8GameWorkSFv(void);
extern void *memcpy(void*, const void*, u32);
extern s32 strcmp(const char*, const char*);
extern s32 getPlayerNum__2npFv(void);
extern void setPlayerNum__2npFi(s32);
extern void setPlayerPad__2npFQ2_2np12GW_PLAYER_IDQ2_2np9GW_PAD_ID(s32,s32);
extern void setPlayerCom__2npFQ2_2np12GW_PLAYER_IDb(s32,s32);
extern void setPlayerComLevel__2npFQ2_2np12GW_PLAYER_IDQ2_2np15GW_COM_LEVEL_ID(s32,s32);
extern void setPlayerOrder__2npFQ2_2np12GW_PLAYER_IDQ2_2np8GW_ORDER(s32,s32);
extern void setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(s32,s32);

// The game keeps 5 live records at +4 and a 5-record backup right after them at +0xe0.
// Moving the backup here leaves room for player ids 0..7 behind the original accessors.
static u8 g_backup[8*REC]; static s32 g_backupNum;
void hook_saveBackupPlayerWork__2npFv(void){
    u8 *g=instance__Q2_2np8GameWorkSFv(); memcpy(g_backup,g+4,sizeof g_backup); g_backupNum=getPlayerNum__2npFv(); *(s32*)(g+0x1d4)=g_backupNum; }
void hook_loadBackupPlayerWork__2npFv(void){
    u8 *g=instance__Q2_2np8GameWorkSFv(); memcpy(g+4,g_backup,sizeof g_backup); setPlayerNum__2npFi(g_backupNum); }

// More than four players and not in the menu: after an eight-player game the menu still finds the old number.
extern void *NDGS_RPLMODULE__Fv(void);
static s32 many(void){ if(getPlayerNum__2npFv()<=4) return 0;
    u8 *r=NDGS_RPLMODULE__Fv(); const char *m=r?(const char*)*(u32*)(r+0x6e0):0; return !m||strcmp(m,"menu")!=0; }

// Memory: heap 0 (28 MB) holds the characters' animations and thousands of small blocks. Four players use 16 MB of it, eight would fill it and every
// small request would take the slow way through the game's own fallback. Heap 5, the first fallback, has more than 70 MB free, so large blocks go there directly.
extern void *orig_alloc__6NdHeapSFiUiT1PCcT1(s32,u32,u32,const char*,u32);
#ifdef LEAK             // memory check: large blocks still held two minigames after they were taken, printed at every minigame (leakLog)
static struct{ void *p; u32 size,line,lr[7]; const char *file; short heap,epoch; } g_leak[6000]; static s32 g_epoch;
static void *leakAdd(void *p,s32 heap,u32 size,const char *file,u32 line){ if(!p||size<LEAK) return p;
    for(s32 i=0;i<6000;i++) if(!g_leak[i].p){ u32 *sp=__builtin_frame_address(0); g_leak[i].p=p; g_leak[i].size=size; g_leak[i].file=file; g_leak[i].line=line; g_leak[i].heap=heap; g_leak[i].epoch=g_epoch;
        s32 k=0; for(;k<7;k++){ sp=(u32*)*sp; if(!sp) break; g_leak[i].lr[k]=sp[1]; } for(;k<7;k++) g_leak[i].lr[k]=0; break; }
    return p; }
extern void orig_free__6NdHeapSFPvi(void*,s32);
void hook_free__6NdHeapSFPvi(void *p,s32 h){ if(p) for(s32 i=0;i<6000;i++) if(g_leak[i].p==p){ g_leak[i].p=0; break; } orig_free__6NdHeapSFPvi(p,h); }
#endif
void *hook_alloc__6NdHeapSFiUiT1PCcT1(s32 heap,u32 size,u32 align,const char *file,u32 line){
    if(heap==0&&size>=0x1000){ u8 *r=NDGS_RPLMODULE__Fv(); const char *m=r?(const char*)*(u32*)(r+0x6e0):0;       // boards only: getPlayerNum would create its object too early
        if(m&&m[0]=='n'&&m[1]=='p'&&m[2]=='g'&&getPlayerNum__2npFv()>4) heap=5; }
#ifdef LEAK
    return leakAdd(orig_alloc__6NdHeapSFiUiT1PCcT1(heap,size,align,file,line),heap,size,file,line); }
#else
    return orig_alloc__6NdHeapSFiUiT1PCcT1(heap,size,align,file,line); }
#endif

// Per-player colours. The outfit files stop at six colours, the interface colour tables at five.
static const s32 outfit[8]={0,1,2,3,4,5,4,5};
#define OUTFIT(i) ((u32)(i)<8?outfit[i]:(i))
extern void orig_setColor__Q2_2np12MiiCharacterFQ2_2np12GW_PLAYER_ID(void*,s32);
// Endings of the outfit files by colour (used through nexpy_8p.edit). The game has six; 6-9 are the new shirts 5-8 (tools/make_shirts.py).
#define SFX(c) "_" c ".mcf\0\0\0\0\0\0\0\0\0\0_" c "_ibl.mcf\0\0\0\0\0"
const char suffix8[10][32]={SFX("b"),SFX("r"),SFX("g"),SFX("y"),SFX("p"),SFX("w"),SFX("5"),SFX("6"),SFX("7"),SFX("8")};
#define RUNNER 37                                 // outfit with a number plate, worn on Highway Rollers and Balldozer
#define GAMBLER 0x52                              // waistcoat, opening scene of Balldozer
#ifndef EXPLORER
#define EXPLORER 8                                // worn on GamePad Island
#endif
void hook_setColor__Q2_2np12MiiCharacterFQ2_2np12GW_PLAYER_ID(void *m,s32 i){
    s32 o=*(s32*)((u8*)m+0x4d8); if((u32)i-4<4&&many()&&(o==RUNNER||o==EXPLORER||o==GAMBLER)){ orig_setColor__Q2_2np12MiiCharacterFQ2_2np12GW_PLAYER_ID(m,i+2); return; }
    orig_setColor__Q2_2np12MiiCharacterFQ2_2np12GW_PLAYER_ID(m,OUTFIT(i)); }
extern void orig_setHelmetColor__Q2_2np12MiiCharacterFQ2_2np12GW_PLAYER_ID(void*,s32);
void hook_setHelmetColor__Q2_2np12MiiCharacterFQ2_2np12GW_PLAYER_ID(void *m,s32 i){ orig_setHelmetColor__Q2_2np12MiiCharacterFQ2_2np12GW_PLAYER_ID(m,OUTFIT(i)); }
// Entries 0-3 are the game's own; the lookups are plain table reads, so they are replaced whole.
static const u32 colour[8]={0x008cffff,0xed3333ff,0x0f9d0cff,0xff9b00ff,0x9b3cdcff,0x8c8c96ff,0xff5fb4ff,0x00c3c3ff};
static const u32 lytColour[8]={0x003cbe00,0xb4000000,0x006e0000,0xc8640000,0x5a14a000,0x46465000,0xc8286e00,0x00787800};
// getPlayerColorF keeps its result pointer in r6 across this call, so nothing but r0 and r3 may change.
__asm__(".globl hook_getPlayerColor__2npFQ2_2np12GW_PLAYER_ID\nhook_getPlayerColor__2npFQ2_2np12GW_PLAYER_ID: mflr 0\n stw 0,4(1)\n stwu 1,-48(1)\n stw 4,8(1)\n stw 5,12(1)\n stw 6,16(1)\n stw 7,20(1)\n stw 8,24(1)\n stw 9,28(1)\n stw 10,32(1)\n stw 11,36(1)\n stw 12,40(1)\n bl playerColor\n lwz 4,8(1)\n lwz 5,12(1)\n lwz 6,16(1)\n lwz 7,20(1)\n lwz 8,24(1)\n lwz 9,28(1)\n lwz 10,32(1)\n lwz 11,36(1)\n lwz 12,40(1)\n"
        " lwz 0,52(1)\n mtlr 0\n addi 1,1,48\n blr\n");
u32 playerColor(s32 i){ return i==4&&!many()?0x6e6e00ff:colour[i&7]; }
u32 hook_getPlayerLytColor__2npFQ2_2np12GW_PLAYER_ID(s32 i){ return i==4&&!many()?0x91919100:lytColour[i&7]; }

// Pointer: the texture table has rows for four remotes plus one spare, so players 5-8 show the pointer of the remote they share.
extern s32 getPlayerPad__2npFQ2_2np12GW_PLAYER_ID(s32); extern s32 getPlayerCom__2npFQ2_2np12GW_PLAYER_ID(s32);
extern void setPad__Q2_2np14TaskCursorBaseFQ2_2np9GW_PAD_ID(void*,s32); extern void setManualEnable__Q2_2np14TaskCursorBaseFb(void*,s32);
extern void *orig___ct__Q2_2np10TaskCursorFQ2_2np12GW_PLAYER_IDiT2b(void*,s32,s32,s32,s32);
void *hook___ct__Q2_2np10TaskCursorFQ2_2np12GW_PLAYER_IDiT2b(void *c,s32 id,s32 a,s32 b,s32 f){
    if(id<4 || id>7 || !many()) return orig___ct__Q2_2np10TaskCursorFQ2_2np12GW_PLAYER_IDiT2b(c,id,a,b,f);
    c=orig___ct__Q2_2np10TaskCursorFQ2_2np12GW_PLAYER_IDiT2b(c,id&3,a,b,f);
    if(c){ setPad__Q2_2np14TaskCursorBaseFQ2_2np9GW_PAD_ID(c,getPlayerPad__2npFQ2_2np12GW_PLAYER_ID(id));
           setManualEnable__Q2_2np14TaskCursorBaseFb(c,getPlayerCom__2npFQ2_2np12GW_PLAYER_ID(id)); }
    return c;
}

// Mii faces: the icon manager holds five; faces for players 5-8 live here and share the manager's lifetime.
extern void *__ct__Q2_2np7MiiIconFv(void*); extern void __dt__Q2_2np7MiiIconFv(void*,s32);
extern void createFromPlayerId__Q2_2np7MiiIconFiUiN52(void*,s32,u32,u32,u32,u32,u32,u32);
extern void *getIconTexture__Q2_2np7MiiIconFQ3_2np7MiiIcon9ICON_SIZE(void*,s32);
extern void *orig___ct__Q2_2np10MiiIconManFv(void*); extern void orig___dt__Q2_2np10MiiIconManFv(void*,s32);
extern void orig_remake__Q2_2np10MiiIconManFv(void*); extern void orig_createIcon__Q2_2np10MiiIconManFi(void*,s32);
static void *g_face[4],*g_faceMan;
static void faceMake(s32 id){ void **f=&g_face[id-4]; if(*f) return;
    *f=__ct__Q2_2np7MiiIconFv(0); if(*f) createFromPlayerId__Q2_2np7MiiIconFiUiN52(*f,id,7,1,0,1,0x100,0); }
static void faceAll(void){ s32 n=getPlayerNum__2npFv(); if(many()) for(s32 i=4;i<n&&i<8;i++) faceMake(i); }
static void faceFree(void){ for(s32 i=0;i<4;i++) if(g_face[i]){ __dt__Q2_2np7MiiIconFv(g_face[i],3); g_face[i]=0; } }
void *hook___ct__Q2_2np10MiiIconManFv(void *m){ for(s32 i=0;i<4;i++) g_face[i]=0; m=orig___ct__Q2_2np10MiiIconManFv(m); g_faceMan=m; if(m) faceAll(); return m; }
void hook___dt__Q2_2np10MiiIconManFv(void *m,s32 f){ if(m) faceFree(); g_faceMan=0; orig___dt__Q2_2np10MiiIconManFv(m,f); }
void hook_remake__Q2_2np10MiiIconManFv(void *m){ faceFree(); orig_remake__Q2_2np10MiiIconManFv(m); faceAll(); }
void hook_createIcon__Q2_2np10MiiIconManFi(void *m,s32 id){ if(id>=4&&id<8&&many()) faceMake(id); else orig_createIcon__Q2_2np10MiiIconManFi(m,id); }
void *hook_getIconTexture__Q2_2np10MiiIconManFiQ3_2np7MiiIcon9ICON_SIZE(void *m,s32 id,s32 size){
    void *f=((void**)m)[1+(id&7&(id>4?3:7))];                    // ids above 4 would read past the manager's array
    if(id>=4&&id<8&&many()){ faceMake(id); f=g_face[id-4]; }
    return f?getIconTexture__Q2_2np7MiiIconFQ3_2np7MiiIcon9ICON_SIZE(f,size):0; }

// Score panels (StatusMan, used by The Balldozer and Teammate Madness) hold five at most. Players 5-8 get four more panels here; everything that names a
// player goes through getStatus. Waiting players stand in a column (places 1..n), so with more than four it gets narrower.
#define SM_CREATE __CPR122__create__Q2_2np9StatusManFQ3_2npJ14J11STATUS_TYPEQ3_2npJ14J15STATUS_POS_TYPEiPQ3_2npJ14J13STATUS_PLAYERT3
#define SM_PLACE __CPR104__changePlayerPosition__Q2_2np9StatusManFQ3_2npJ28J13STATUS_PLAYERiQ3_2npJ28J15STATUS_POS_TYPE
#define CAT_(a,b) a##b
#define CAT(a,b) CAT_(a,b)
extern void *alloc__6NdHeapSFiUiT1PCcT1(s32,u32,u32,const char*,u32); extern void *__ct__Q2_2np6StatusFiN21(void*,s32,s32,s32); extern void __dt__Q2_2np6StatusFv(void*,s32);
extern void changeColor__Q2_2np6StatusFi(void*,s32); extern void setAlpha__Q2_2np6StatusFf(void*,float); extern void setObjAnimEnd__Q2_2np6StatusFv(void*);
extern void setMiiIcon__Q2_2np6StatusFP12NdResTexturei(void*,void*,s32); extern void setDispMode__Q2_2np6StatusFQ2_7NdSys2D13N2D_DISP_MODE(void*,s32);
extern void getPosition__Q2_2np6StatusFv(void*,float*); extern void setPosition__Q2_2np6StatusFfT1(void*,float,float); extern void setScale__Q2_2np6StatusFf(void*,float);
extern void CAT(orig_,SM_CREATE)(u8*,s32,s32,s32,const s32*,s32); extern void orig___dt__Q2_2np9StatusManFv(u8*,s32); extern void orig_update__Q2_2np9StatusManFv(u8*); extern void orig_in__Q2_2np9StatusManFv(u8*);
extern void orig_setDispMode__Q2_2np9StatusManFQ2_7NdSys2D13N2D_DISP_MODE(u8*,s32); extern void CAT(orig_,SM_PLACE)(u8*,s32,s32,s32);
u8 *g_man; void *g_more[4];
void CAT(hook_,SM_CREATE)(u8 *m,s32 type,s32 pos,s32 n,const s32 *ids,s32 x){
    static const s32 four[4]={0,1,2,3}; if(n<=4||!many()){ CAT(orig_,SM_CREATE)(m,type,pos,n,ids,x); return; }
    CAT(orig_,SM_CREATE)(m,type,pos,4,four,x); g_man=m;
    for(s32 i=0;i<4;i++){ void *s=g_more[i]=alloc__6NdHeapSFiUiT1PCcT1(0,0x8c,0x20,0,0); if(!s) continue;
        __ct__Q2_2np6StatusFiN21(s,type,i,x); changeColor__Q2_2np6StatusFi(s,4+i); if(g_faceMan) setMiiIcon__Q2_2np6StatusFP12NdResTexturei(s,hook_getIconTexture__Q2_2np10MiiIconManFiQ3_2np7MiiIcon9ICON_SIZE(g_faceMan,4+i,1),0);
        setAlpha__Q2_2np6StatusFf(s,*(float*)(m+0x44)); } }
void hook___dt__Q2_2np9StatusManFv(u8 *m,s32 f){ if(m&&m==g_man){ g_man=0; for(s32 i=0;i<4;i++) if(g_more[i]) __dt__Q2_2np6StatusFv(g_more[i],3); } orig___dt__Q2_2np9StatusManFv(m,f); }
// getStatus(m,id): the game's own callers count on every register except r0, r3 and r12 staying as it was, so no C here.
__asm__(".globl hook_getStatus__Q2_2np9StatusManFQ3_2np9StatusMan13STATUS_PLAYER\nhook_getStatus__Q2_2np9StatusManFQ3_2np9StatusMan13STATUS_PLAYER:\n"
        " slwi 0,4,2\n lis 12,g_man@ha\n lwz 12,g_man@l(12)\n cmplw 7,12,3\n bne 7,1f\n cmplwi 7,4,4\n blt 7,1f\n lis 12,(g_more-16)@ha\n addi 12,12,(g_more-16)@l\n lwzx 3,12,0\n blr\n"
        "1: add 12,3,0\n lwz 3,0x30(12)\n blr\n");
void hook_update__Q2_2np9StatusManFv(u8 *m){ s32 fade=*(s32*)(m+0x48); orig_update__Q2_2np9StatusManFv(m); if(m==g_man&&fade) for(s32 i=0;i<4;i++) setAlpha__Q2_2np6StatusFf(g_more[i],*(float*)(m+0x44)); }
void hook_in__Q2_2np9StatusManFv(u8 *m){ orig_in__Q2_2np9StatusManFv(m); if(m==g_man) for(s32 i=0;i<4;i++) setObjAnimEnd__Q2_2np6StatusFv(g_more[i]); }
void hook_setDispMode__Q2_2np9StatusManFQ2_7NdSys2D13N2D_DISP_MODE(u8 *m,s32 mode){ orig_setDispMode__Q2_2np9StatusManFQ2_7NdSys2D13N2D_DISP_MODE(m,mode); if(m==g_man) for(s32 i=0;i<4;i++) setDispMode__Q2_2np6StatusFQ2_7NdSys2D13N2D_DISP_MODE(g_more[i],mode); }
#define PANEL 0.72f
void CAT(hook_,SM_PLACE)(u8 *m,s32 id,s32 at,s32 pos){
    if(m!=g_man||(u32)id>7){ CAT(orig_,SM_PLACE)(m,id,at,pos); return; }
    void *keep=*(void**)(m+0x30),*s; if(id>3){ *(void**)(m+0x30)=g_more[id-4]; id=0; } s=*(void**)(m+0x30+4*id);          // the original reads the panel straight from the object
    if(at<=0){ CAT(orig_,SM_PLACE)(m,id,at,pos); setScale__Q2_2np6StatusFf(s,1); }
    else{ float a[2],b[2],k=(1-PANEL)*0.5f; CAT(orig_,SM_PLACE)(m,id,2,pos); getPosition__Q2_2np6StatusFv(s,b); CAT(orig_,SM_PLACE)(m,id,1,pos); getPosition__Q2_2np6StatusFv(s,a);
        float w=((float*)s)[1]*k,h=((float*)s)[2]*k; b[0]=a[0]+(b[0]-a[0])*PANEL*(float)(at-1); b[1]=a[1]+(b[1]-a[1])*PANEL*(float)(at-1);
        setPosition__Q2_2np6StatusFfT1(s,b[0]+(a[0]<0?-w:w),b[1]+(a[1]<0?-h:h)); setScale__Q2_2np6StatusFf(s,PANEL); }
    *(void**)(m+0x30)=keep; }

// The Balldozer's chart is prepared at the start for players 1-4 and again for the best four. Layouts are released a frame after they are
// deleted and the table for them is limited, so the board first asks for a clean-up only (0x80).
extern void orig___CPR73__setup__Q2_2np16TaskNpg009ResultFRCQ3_2npJ13J13tagSetupInfo2(void*,const s32*); extern void cleanup__Q2_2np16TaskNpg009ResultFv(void*);
void hook___CPR73__setup__Q2_2np16TaskNpg009ResultFRCQ3_2npJ13J13tagSetupInfo2(void *t,const s32 *info){
    if(*info==0x80) cleanup__Q2_2np16TaskNpg009ResultFv(t); else orig___CPR73__setup__Q2_2np16TaskNpg009ResultFRCQ3_2npJ13J13tagSetupInfo2(t,info); }

// Number of players as a minigame sees it; The Balldozer uses it on the board too. The original counts at most four. A board can fix it for a moment (gate 4).
static s32 g_mgNum; static s32 g_seatNum; extern s32 orig_getMgPlayerNum__2npFv(void);
s32 hook_getMgPlayerNum__2npFv(void){ return g_mgNum?g_mgNum:g_seatNum?4:many()?getPlayerNum__2npFv():orig_getMgPlayerNum__2npFv(); }

// Numbered artwork: layouts ask for images such as win_pop_player5, order_5p or base_rest0_5. If the archive has no such picture,
// use the 1-4 version (last digit 5-8 in the name whose 1-4 twin exists).
extern void *orig_GetResource__Q3_2nw3lyt19ArcResourceAccessorFUiPCcPUi(void*,u32,const char*,u32*);
// "1 to 4 players" in the menu is made of digit pictures. w8_info/w8_list are copies of the two pictures with an 8 in place of the 4 (see menu_8p.c).
#include "digits.h"
extern void DCFlushRange(void*,u32);
static void *digits(void *a,s32 list,u32 *size){
    static u8 mem[2][0x4028+0x2000]; u8 *d=(u8*)(((u32)mem[list]+0x1fff)&~0x1fffu); u32 n=0;
    const u8 *g=orig_GetResource__Q3_2nw3lyt19ArcResourceAccessorFUiPCcPUi(a,0x74696d67,list?"num_player_sel^q.bflim":"num_player^t.bflim",&n); if(!g||n!=0x4028) return 0;
    memcpy(d,g,n); for(s32 i=0;i<100;i++) if(list) memcpy(d+digit_list[i].off,digit_list[i].b,16); else memcpy(d+digit_info[i].off,digit_info[i].b,16);
    DCFlushRange(d,n); if(size) *size=n; return d; }
// w8_two: two of the little figures of the player count buttons side by side. The picture is 62 wide in memory for 128, so the second one fits in.
static u32 block(u32 x,u32 y){                                                // address of a 4x4 block in this picture (128 wide, 16 bytes a block)
    u32 px=((y&1)|(x&1)<<1|(x>>1&1)<<2|(x>>2&1)<<3|(y>>1&1)<<4|(y>>2&1)<<5)*16, pipe=(y>>3^x>>3)&1, bank=(((y>>5^x>>3)&1)|((y>>4^x>>4)&1)<<1)^2, t=px+((x>>5)+(y>>4))*1024;
    return (t&~0xffu)<<3|bank<<9|pipe<<8|(t&0xff); }
static void *twoFaces(void *a,u32 *size){
    static u8 mem[0x4028+0x2000]; u8 *d=(u8*)(((u32)mem+0x1fff)&~0x1fffu); u32 n=0;
    const u8 *g=orig_GetResource__Q3_2nw3lyt19ArcResourceAccessorFUiPCcPUi(a,0x74696d67,"rule_player^q.bflim",&n); if(!g||n!=0x4028) return 0;
    memcpy(d,g,n); for(u32 y=0;y<20;y++) for(u32 x=0;x<16;x++) memcpy(d+block(x+16,y),g+block(x,y),16);
    d[0x401c]=0; d[0x401d]=126; DCFlushRange(d,n); if(size) *size=n; return d; }
void *hook_GetResource__Q3_2nw3lyt19ArcResourceAccessorFUiPCcPUi(void *a,u32 type,const char *name,u32 *size){
    void *r=orig_GetResource__Q3_2nw3lyt19ArcResourceAccessorFUiPCcPUi(a,type,name,size); char b[96]; s32 i;
    if(!r&&type==0x74696d67&&name&&name[0]=='w'&&name[1]=='8'&&name[2]=='_') return name[3]=='t'?twoFaces(a,size):digits(a,name[3]=='l',size);
    if(r||type!=0x74696d67||!name||!many()) return r;             // 'timg'
    for(i=0;name[i]&&i<95;i++) b[i]=name[i];
    if(name[i]) return r;
    b[i]=0; while(!r&&--i>=0) if(b[i]>='5'&&b[i]<='8'){ b[i]-=4; r=orig_GetResource__Q3_2nw3lyt19ArcResourceAccessorFUiPCcPUi(a,type,b,size); b[i]+=4; }
    return r;
}

// Name cards on the title screen: the original handles up to five; add the rest and use a 2x4 grid.
#define PUSHCARD __CPR116__push_back__Q2_3std88vector__tm__74_PQ2_2np14LytEntryPlayerQ2_3std41allocator__tm__24_PQ2_2npJ42JFRCZ1Z_v
extern void orig___CPR76__setup__Q2_2np17TelopEntryPlayersFUiRCQ3_2npJ13J12tagMiiTexSet(void*,u32,void**);
extern void *__ct__Q2_2np14LytEntryPlayerFv(void*); extern void setup__Q2_2np14LytEntryPlayerFQ2_2np12GW_PLAYER_IDP18NdResRenderTexture(void*,s32,void*);
extern void PUSHCARD(void*,void**);
extern void setPosition__Q2_2np6LayoutFRC9NdVector3(void*,const float*); extern void setScale__Q2_2np6LayoutFRC9NdVector2(void*,const float*);
extern void setDisp__Q2_2np6LayoutFb(void*,s32); extern void *getLyt__Q2_2np17TelopEntryPlayersCFQ2_2np12GW_PLAYER_ID(void*,s32);
void hook___CPR76__setup__Q2_2np17TelopEntryPlayersFUiRCQ3_2npJ13J12tagMiiTexSet(u8 *t,u32 n,void **faces){
    orig___CPR76__setup__Q2_2np17TelopEntryPlayersFUiRCQ3_2npJ13J12tagMiiTexSet(t,n>5?4:n,faces);
    if(n<=5||!many()) return;                         // five is the game's own four-plus-GamePad case
    for(u32 i=4;i<n&&i<8;i++){ void *l=__ct__Q2_2np14LytEntryPlayerFv(0); if(!l) return;
        setup__Q2_2np14LytEntryPlayerFQ2_2np12GW_PLAYER_IDP18NdResRenderTexture(l,i,0); setDisp__Q2_2np6LayoutFb(l,0); PUSHCARD(t+4,&l); }
    for(u32 i=0;i<n;i++){ void *l=getLyt__Q2_2np17TelopEntryPlayersCFQ2_2np12GW_PLAYER_ID(t,i); if(!l) continue;
        float p[3]={(i&1)?250.0f:-250.0f,-125.0f+112.0f*(float)(i>>1),0},k[2]={0.72f,0.72f};
        setPosition__Q2_2np6LayoutFRC9NdVector3(l,p); setScale__Q2_2np6LayoutFRC9NdVector2(l,k); }
}

// Screens that only need "a full game" and have data for at most four players: they see 4 while they run.
#define AS4(ret,name,params,args) extern ret orig_##name params; ret hook_##name params { \
    s32 n_=getPlayerNum__2npFv(); if(n_>4) setPlayerNum__2npFi(4); ret r_=orig_##name args; if(n_>4) setPlayerNum__2npFi(n_); return r_; }
AS4(s32,setup__Q4_2np3npg7NpgInst4ImplFPCc,(void *a,const char *b),(a,b))        // rules window: npgXXX_rule_{2,3,4}p.csv

// Heats. Minigames only know four players, so with more than four a minigame runs twice, each time with four players in slots 0-3. The two
// groups are mixed anew for every minigame (heats.h), and a player may get another remote for it. This lives in the module switcher, so every board gets it. One-against-three games run once.
// Launch parameter HEAT_EVENT ("did the current player win?" games): ranks stay per heat, so there are two winners.
#define HEAT_EVENT 0x38
#define RIDX(r) (*(s32*)((r)+0xff0))            // depth of the module call stack
#define RBUSY(r) ((r)[0x6e4])                   // a switch is already pending
extern void orig_callRPL__14NdSysRPLModuleFPCciUi(u8*,const char*,s32,u32); extern void orig_gotoRPL__14NdSysRPLModuleFPCciUi(u8*,const char*,s32,u32);
extern void orig_returnRPL__14NdSysRPLModuleFi(u8*,s32);
extern void popRPLHistory__14NdSysRPLModuleFv(u8*); extern u32 randMod__2npFUi(u32);
extern s32 getMgID__2npFv(void); extern void setMgID__2npFQ2_2np7GAME_ID(s32);
extern s32 getMgJudgeType__2npFv(void); extern void setMgJudgeType__2npFQ2_2np14GW_MGJUDGETYPE(s32);
#ifdef MANUAL
#define testSeat(n)
#endif
#ifdef AUTOBOOT
extern void cs_printf__Q2_2np2dbFPCce(const char*,...);
#define TRACE(...) cs_printf__Q2_2np2dbFPCce(__VA_ARGS__)
#ifndef MANUAL
#ifdef COMBOARD             // with ALLCOM=1: CPU on the board too, a person only for the texts around a minigame (wrist strap, results)
static void testSeat(const char *n){ setPlayerCom__2npFQ2_2np12GW_PLAYER_IDb(0,strcmp(n,"nmginst")&&strcmp(n,"nmgresult")); }
#else
static void testSeat(const char *n){ setPlayerCom__2npFQ2_2np12GW_PLAYER_IDb(0,n[0]=='n'&&n[1]=='m'&&n[2]=='g'&&n[3]>='0'&&n[3]<='9'); }   // CPU plays the minigame itself
#endif
#endif
#else
#define TRACE(...)
#define testSeat(n)
#endif
static s32 g_place[8];                         // place inside the own group of the last minigame, for boards that give a prize to every place
static struct{ s32 on,heat,heats,num,base,judge,mgID,event,solo,duel; s32 slot[2][4],group[8],rank[8],score[8]; u8 rec[8*REC]; } H;
#define LIVE(i) ((s32*)(instance__Q2_2np8GameWorkSFv()+4+(i)*REC))
#define R_PAD 1
#define COM(rec) (*(u8*)((s32*)(rec)+2))        // one byte, the three after it are not cleared
#define R_MGRANK 6
#define R_MGSCORE 8

#include "heats.h"
static s32 g_askHeat; extern void *NDGS_RPLMODULE__Fv(void);
static void heatLoad(s32 h){ g_askHeat=-1;                    // put a group into player slots 0-3
    for(s32 s=0;s<4;s++){ memcpy(LIVE(s),H.rec+H.slot[h][s]*REC,REC); if(!H.duel&&!getPlayerCom__2npFQ2_2np12GW_PLAYER_ID(s)&&LIVE(s)[R_PAD]!=4) LIVE(s)[R_PAD]=s;   // 4 = GamePad, one against three
       
        setPlayerOrder__2npFQ2_2np12GW_PLAYER_IDQ2_2np8GW_ORDER(s,s); if(!H.judge) setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(s,H.duel&&s>1?-1:s); }
    if(H.duel&&LIVE(0)[R_PAD]==LIVE(1)[R_PAD]&&!getPlayerCom__2npFQ2_2np12GW_PLAYER_ID(0)&&!getPlayerCom__2npFQ2_2np12GW_PLAYER_ID(1)) LIVE(1)[R_PAD]=LIVE(0)[R_PAD]?0:1;      // two who share a remote
    setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(4,-1); setPlayerNum__2npFi(4);
    setMgID__2npFQ2_2np7GAME_ID(H.mgID); setMgJudgeType__2npFQ2_2np14GW_MGJUDGETYPE(H.judge); H.heat=h;
    TRACE("heat %d/%d game %d judge %d players %d %d %d %d\n",h+1,H.heats,H.mgID,H.judge,H.slot[h][0]+1,H.slot[h][1]+1,H.slot[h][2]+1,H.slot[h][3]+1);
}
static void heatStore(void){ for(s32 s=0;s<4;s++){ s32 p=H.slot[H.heat][s]; H.rank[p]=LIVE(s)[R_MGRANK]; H.score[p]=LIVE(s)[R_MGSCORE]; } }
static void heatEnd(void){ memcpy(LIVE(0),H.rec,sizeof H.rec); setPlayerNum__2npFi(H.num); H.on=0; }
static void heatBegin(u8 *r,s32 event){
    s32 solo=-1; H.num=getPlayerNum__2npFv(); H.judge=getMgJudgeType__2npFv(); H.mgID=getMgID__2npFv(); H.base=RIDX(r); H.event=event; H.heats=2; H.duel=0;
    for(s32 i=H.num;i<8;i++){ setPlayerCom__2npFQ2_2np12GW_PLAYER_IDb(i,1); LIVE(i)[R_PAD]=i&3; }       // empty seats: CPU players
    memcpy(H.rec,LIVE(0),sizeof H.rec);
    u32 human=0,pads=0; u8 pad[8];
    for(s32 i=0;i<8;i++){ H.rank[i]=H.score[i]=0; pad[i]=LIVE(i)[R_PAD]&3; if(!getPlayerCom__2npFQ2_2np12GW_PLAYER_ID(i)){ human|=1u<<i; pads|=1u<<pad[i]; } }
    if(H.judge==1){ H.heats=1;                  // the player on team 0 holds the GamePad, against three others
        for(s32 i=0;i<H.num;i++) if(LIVE(i)[3]==0){ solo=i; break; } }
    s32 two[2]={0,0},teams=0; for(s32 i=0;i<H.num;i++){ s32 t=((s32*)(H.rec+i*REC))[3]; if(t>=0){ teams++; two[t&1]=i; } }
    if(!H.judge&&teams==2&&two[0]!=two[1]){                      // a duel: only these two play, with their own remotes
        H.duel=1; H.heats=1; H.solo=-1; H.slot[0][0]=two[0]; H.slot[0][1]=two[1];
        for(s32 i=0,s=2;s<4;i++) if(i!=two[0]&&i!=two[1]) H.slot[0][s++]=i;
        H.on=1; heatLoad(0); return; }
    H.solo=solo; u32 m=heatPick(human,bits(pads),solo,H.num); if(solo<0&&H.heats==2&&randMod__2npFUi(2)) m=~m&255;
    for(s32 i=0;i<8;i++) H.group[i]=!(m>>i&1);
    heatSeat(m,human,pad,H.slot[0]); if(H.heats==2) heatSeat(~m&255,human,pad,H.slot[1]);
    H.on=1; heatLoad(0);
}
static void heatMerge(void){                    // one ranking for everybody; between the groups a coin decides each place
    s32 key[8];
    for(s32 i=0;i<H.num;i++){ s32 n=0; for(s32 j=0;j<H.num;j++) n+=H.heats==2&&H.group[j]==H.group[i]&&H.rank[j]<H.rank[i]; g_place[i]=n; }
    if(H.duel){ for(s32 i=0;i<H.num;i++) if(i!=H.slot[0][0]&&i!=H.slot[0][1]) H.rank[i]=3; }
    else if(H.heats==1){ s32 others=0; for(s32 s=0;s<4;s++) if(((s32*)(H.rec+H.slot[0][s]*REC))[3]!=0) others=H.rank[H.slot[0][s]];
        for(s32 i=0;i<H.num;i++){ s32 in=0; for(s32 s=0;s<4;s++) in|=H.slot[0][s]==i; if(!in) H.rank[i]=others; } }
    else if(!H.event){ s32 coin[4],draw=1; for(s32 i=0;i<4;i++) coin[i]=randMod__2npFUi(2);
        for(s32 i=0;i<H.num;i++) draw&=H.rank[i]==H.rank[H.slot[H.group[i]][0]];
        for(s32 i=0;i<H.num;i++) key[i]=H.rank[i]*2+(H.group[i]^coin[H.rank[i]&3]);
        for(s32 i=0;i<H.num;i++){ s32 n=0; for(s32 j=0;j<H.num;j++) n+=key[j]<key[i]; H.rank[i]=draw?0:n; } }
    heatEnd(); for(s32 i=0;i<H.num;i++){ LIVE(i)[R_MGRANK]=H.rank[i]; LIVE(i)[R_MGSCORE]=H.score[i]; }
    TRACE("ranks %d %d %d %d %d %d %d %d\n",H.rank[0],H.rank[1],H.rank[2],H.rank[3],H.rank[4],H.rank[5],H.rank[6],H.rank[7]);
}
// Final results: the screens hold four players. While one exists, the four best (by overall rank) sit in player slots 0-3.
static u8 g_seatRec[8*REC];
#define R_NPGRANK 7
static void seatTop(void){
    s32 n=getPlayerNum__2npFv(); if(n<=4||g_seatNum||H.on) return;
    memcpy(g_seatRec,LIVE(0),sizeof g_seatRec); g_seatNum=n; TRACE("results\n");
    for(s32 p=0;p<4;p++) for(s32 i=0;i<n;i++) if(((s32*)(g_seatRec+i*REC))[R_NPGRANK]==p){ memcpy(LIVE(p),g_seatRec+i*REC,REC); break; }
    setPlayerNum__2npFi(4); }
static void seatBack(void){ if(g_seatNum){ memcpy(LIVE(0),g_seatRec,sizeof g_seatRec); setPlayerNum__2npFi(g_seatNum); g_seatNum=0; } }
extern void orig___CPR72__setup__Q2_2np16TaskNpg027ResultFRCQ3_2npJ13J12tagSetupInfo(void*,void*); extern void orig___dt__Q2_2np16TaskNpg027ResultFv(void*,s32);
void hook___CPR72__setup__Q2_2np16TaskNpg027ResultFRCQ3_2npJ13J12tagSetupInfo(void *t,void *i){ seatTop(); orig___CPR72__setup__Q2_2np16TaskNpg027ResultFRCQ3_2npJ13J12tagSetupInfo(t,i); }
void hook___dt__Q2_2np16TaskNpg027ResultFv(void *t,s32 f){ orig___dt__Q2_2np16TaskNpg027ResultFv(t,f); seatBack(); }
extern void orig___dt__Q2_2np16TaskNpg002ResultFv(void*,s32); void hook___dt__Q2_2np16TaskNpg002ResultFv(void *t,s32 f){ orig___dt__Q2_2np16TaskNpg002ResultFv(t,f); seatBack(); }

// Teammate Madness (npg003) is a card table for four: hands, cameras and texts all have four seats. Eight players get two tables that take turns.
// A round is played by one table and then by the other, each time as the original four-player game with its own cards and minigame; the
// players are mixed anew every round. What the board keeps about a player between two scenes (points, hands) is one block in its work area.
#define BLOCK 0x210
#define TROUND 0xd14                           // offset: round
#define THAND(s,round,k) (0x440+(s)*BLOCK+(round)*100+(k)*0x14)
#define TCARD(k) (4+(k)*0x14)                  // offset: card k of the pack, same fields as in a hand
extern void *orig_getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(s32,u32);
static struct{ s32 on,num,base,table,round,swap,last,stage,hold,ask; s32 slot[2][4]; u8 rec[8*REC]; s32 block[8][BLOCK/4]; } T;
static s32 tablePoints(s32 i){ return T.block[i][0]; }
static void tableEnd(void){ memcpy(LIVE(0),T.rec,sizeof T.rec); setPlayerNum__2npFi(T.num); T.on=T.hold=T.swap=T.stage=0; TRACE("tables closed\n"); }
static void tablePick(void){
    u32 human=0,pads=0; u8 pad[8];
    for(s32 i=0;i<8;i++){ s32 *r=(s32*)(T.rec+i*REC); pad[i]=r[R_PAD]&3; if(!COM(r)){ human|=1u<<i; pads|=1u<<pad[i]; } }
    u32 m=heatPick(human,bits(pads),-1,T.num); if(randMod__2npFUi(2)) m=~m&255;
    heatSeat(m,human,pad,T.slot[0]); heatSeat(~m&255,human,pad,T.slot[1]); T.table=0; }
static void tableSeat(s32 own){                // own: everybody keeps the remote from the setup (results)
    for(s32 s=0;s<4;s++){ memcpy(LIVE(s),T.rec+T.slot[T.table][s]*REC,REC); if(!own&&!COM(LIVE(s))) LIVE(s)[R_PAD]=s; LIVE(s)[R_MGRANK]=s;
        setPlayerOrder__2npFQ2_2np12GW_PLAYER_IDQ2_2np8GW_ORDER(s,s); setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(s,s); }
    setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(4,-1); setPlayerNum__2npFi(4); T.hold=1; T.ask=!own;
#ifdef AUTOBOOT
    LIVE(0)[R_PAD]=0;
#endif
    testSeat("board");
    TRACE("table %d round %d players %d %d %d %d\n",T.table+1,T.round+1,T.slot[T.table][0]+1,T.slot[T.table][1]+1,T.slot[T.table][2]+1,T.slot[T.table][3]+1); }
static void tableBegin(void){                  // a new game starts
    if(T.on) tableEnd(); T.num=getPlayerNum__2npFv(); if(T.num<=4) return;
    for(s32 i=T.num;i<8;i++){ setPlayerCom__2npFQ2_2np12GW_PLAYER_IDb(i,1); LIVE(i)[R_PAD]=i&3; }
    memcpy(T.rec,LIVE(0),sizeof T.rec); T.on=1; T.base=RIDX((u8*)NDGS_RPLMODULE__Fv()); T.round=T.swap=T.stage=0;
    for(s32 i=0;i<8;i++){ for(s32 k=0;k<BLOCK/4;k++) T.block[i][k]=-1; T.block[i][0]=0; T.block[i][BLOCK/4-1]=!COM(T.rec+i*REC); }
    tablePick(); tableSeat(0); }
static void tableNext(void){                   // a table has finished its round, the board has just stored everything
    u8 *w=orig_getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(2,0xd24);
    for(s32 s=0;s<4;s++) memcpy(T.block[T.slot[T.table][s]],w+0x43c+s*BLOCK,BLOCK);
    TRACE("points %d %d %d %d %d %d %d %d\n",tablePoints(0),tablePoints(1),tablePoints(2),tablePoints(3),tablePoints(4),tablePoints(5),tablePoints(6),tablePoints(7));
    T.stage=1;
    if(!T.table) T.table=1;
    else if(!T.last){ T.round++; tablePick();
#ifdef TABLEROUND             // board tests: jump to this round; the rounds between get the hands of the first
        if(T.round<TABLEROUND){ for(s32 r=T.round;r<TABLEROUND;r++) for(s32 i=0;i<8;i++){ memcpy((u8*)T.block[i]+4+r*100,(u8*)T.block[i]+4,100); T.block[i][126+r]=T.block[i][126]; } T.round=TABLEROUND; }
#endif
    } else {                                   // all rounds played: the best four sit down for the results
        T.stage=2; T.table=0;
        for(s32 i=0;i<8;i++){ s32 n=0; for(s32 j=0;j<8;j++) n+=tablePoints(j)>tablePoints(i)||(j<i&&tablePoints(j)==tablePoints(i)); if(n<4) T.slot[0][n]=i; } }
    tableSeat(T.stage==2);
    for(s32 s=0;s<4;s++) memcpy(w+0x43c+s*BLOCK,T.block[T.slot[T.table][s]],BLOCK);
    *(s32*)(w+TROUND)=T.round;
    if(T.stage==1) for(s32 s=0;s<4;s++) for(s32 k=0;k<5;k++) memcpy(w+THAND(s,T.round,k),w+TCARD(s*5+k),0x14); }      // any hand, only so that the board finds one when it loads; new cards follow
static s32 tableCmd(s32 c){
    switch(c){
    case 0: tableBegin(); return 0;
    case 1: c=T.on?T.stage:0; T.stage=0; return c;        // how the board has to start: 0 as it wants, 1 new cards, 2 results
    case 2: case 3: T.swap=1; T.last=c==3; return 0;      // the table is done with its round / with the last round
    case 4: return T.on;
    case 5: return T.on&&T.hold;                          // the board waits (remotes change hands)
    case 6: return T.round;
    } return 0; }

// The boards import only some functions of the main program. All of them know getNPGWorkArea, so areas from 0x800 on are requests to this file.
extern void *orig_getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(s32,u32);
#ifdef AUTOBOOT
extern void cs_printf__Q2_2np2dbFPCce(const char*,...);
#endif
static s32 g_lead;                                           // for the texts: top four level on points
void *hook_getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(s32 rule,u32 v){
    switch(rule){
    case 0x801: return LIVE(0);                              // the eight player records
    case 0x802: return (void*)many();
    case 0x803: seatTop(); return 0;                         // best four (by overall rank) to slots 0-3
    case 0x804: g_mgNum=v; return 0;
    case 0x805: g_lead=v; return 0;
#ifdef AUTOBOOT
    case 0x806: return (void*)cs_printf__Q2_2np2dbFPCce;
#else
    case 0x806: return 0;
#endif
    case 0x807: return (void*)getPlayerNum__2npFv();
    case 0x808: return (void*)g_place[v&7];
    case 0x809: return (void*)tableCmd(v);
    } return orig_getNPGWorkArea__2npFQ2_2np11GW_MAINRULEUi(rule,v); }

void hook_callRPL__14NdSysRPLModuleFPCciUi(u8 *r,const char *name,s32 a,u32 b){
    if(!RBUSY(r)){ seatBack(); TRACE("call %s depth %d players %d\n",name,RIDX(r),getPlayerNum__2npFv());
        if(H.on&&RIDX(r)<H.base) heatEnd();      // the board itself was left
        if(T.on&&RIDX(r)<T.base) tableEnd();
        if(T.on&&T.swap&&!strcmp(name,"nmginst")){ T.swap=0; tableNext(); testSeat("board"); orig_returnRPL__14NdSysRPLModuleFi(r,0); return; }      // no minigame: the board loads again
        if(!H.on&&getPlayerNum__2npFv()>4&&!strcmp(name,"nmginst")){ heatBegin(r,a==HEAT_EVENT); a=0; } }
#ifndef SKIPJUDGE
#define SKIPJUDGE -1       // -DSKIPJUDGE=0 with SKIPMG: skip only the normal minigames, play 1 vs Rivals
#endif
#ifdef LEAK
    if(!RBUSY(r)&&!strcmp(name,"nmginst")){ g_epoch++; for(s32 i=0;i<6000;i++) if(g_leak[i].p&&g_leak[i].epoch>0&&g_leak[i].epoch<=g_epoch-2)
        TRACE("leak at %d: from %d heap %d size %u %s:%d by %08x %08x %08x %08x %08x %08x %08x\n",g_epoch,g_leak[i].epoch,g_leak[i].heap,g_leak[i].size,g_leak[i].file?g_leak[i].file:"-",g_leak[i].line,
            g_leak[i].lr[0],g_leak[i].lr[1],g_leak[i].lr[2],g_leak[i].lr[3],g_leak[i].lr[4],g_leak[i].lr[5],g_leak[i].lr[6]); }
#endif
#ifdef SKIPMG               // board tests: no minigame, random ranks, straight back to the board
    if(!RBUSY(r)&&!strcmp(name,"nmginst")&&(SKIPJUDGE<0||getMgJudgeType__2npFv()==SKIPJUDGE)){ s32 k=randMod__2npFUi(4); for(s32 h=0;;h++){ for(s32 i=0;i<4;i++) LIVE(i)[R_MGRANK]=(i+k)&3;
        if(!H.on) break; heatStore(); if(h+1<H.heats) heatLoad(h+1); else { heatMerge(); break; } } orig_returnRPL__14NdSysRPLModuleFi(r,0); return; }
#endif
    testSeat(name); orig_callRPL__14NdSysRPLModuleFPCciUi(r,name,a,b);
}
void hook_gotoRPL__14NdSysRPLModuleFPCciUi(u8 *r,const char *name,s32 a,u32 b){
    if(!RBUSY(r)){ seatBack(); TRACE("goto %s depth %d\n",name,RIDX(r)); if(H.on&&RIDX(r)<=H.base) heatEnd(); if(T.on&&(RIDX(r)<=T.base||!strcmp(name,"menu"))) tableEnd(); }
    testSeat(name); orig_gotoRPL__14NdSysRPLModuleFPCciUi(r,name,a,b);
}
void hook_returnRPL__14NdSysRPLModuleFi(u8 *r,s32 n){
    if(!RBUSY(r)){ seatBack(); s32 to=RIDX(r)-(n>0?n:0); TRACE("return %d depth %d\n",n,RIDX(r));
        if(T.on&&to<T.base) tableEnd();
        if(H.on&&to==H.base){ heatStore();
            if(H.heat+1<H.heats){ heatLoad(H.heat+1); while(RIDX(r)>to) popRPLHistory__14NdSysRPLModuleFv(r); orig_callRPL__14NdSysRPLModuleFPCciUi(r,"nmginst",0,0); return; }
            heatMerge(); }
        else if(H.on&&to<H.base) heatEnd(); }
    testSeat("board"); orig_returnRPL__14NdSysRPLModuleFi(r,n);
}
// The result screen starts loading the board early; not when another heat comes first.
s32 hook_checkMainRuleRPL__Q2_2np7preloadFPCc(const char *n){
    static const char *const board[9]={"npg001","npg002","npg003","npg009","npg030","npg031","npg033","npg035","npg027"};
    if(H.on&&H.heat+1<H.heats) return 0;
    for(s32 i=0;i<9;i++) if(!strcmp(n,board[i])) return 1;
    return 0; }

// Turn-order strip: it has four places. With more players it shows the page that holds the current player: the first four or the last four (it refuses a single one).
typedef struct{ s32 head; s32 *begin,*end,*cap; } IntVec;
#define ORD_SETUP setup__Q2_2np14LytPlayerOrderFRCQ2_3std43vector__tm__29_iQ2_3std18allocator__tm__2_i
extern void CAT(orig_,ORD_SETUP)(u8*,IntVec*); extern void orig_in__Q2_2np14LytPlayerOrderFb(u8*,s32);
static struct{ u8 *o; s32 n,page,id[8]; } g_strip[4];
static void stripPage(s32 k,s32 page){
    s32 v[4]; IntVec w; s32 first=page?g_strip[k].n-4:0; for(s32 i=0;i<4;i++) v[i]=g_strip[k].id[(first+i)&7];
    w.head=0; w.begin=v; w.end=w.cap=v+4; g_strip[k].page=page; CAT(orig_,ORD_SETUP)(g_strip[k].o,&w); }
static s32 stripFind(u8 *o){ for(s32 k=0;k<4;k++) if(g_strip[k].o==o) return k; return -1; }
void CAT(hook_,ORD_SETUP)(u8 *o,IntVec *v){
    static u32 next; s32 n=v->begin?v->end-v->begin:0, k=stripFind(o);
    if(n<=4){ if(k>=0) g_strip[k].o=0; CAT(orig_,ORD_SETUP)(o,v); return; }
    if(k<0){ k=next++&3; g_strip[k].o=o; }
    g_strip[k].n=n>8?8:n; for(s32 i=0;i<g_strip[k].n;i++) g_strip[k].id[i]=v->begin[i];
    stripPage(k,0); }
static s32 g_turnPlayer,g_turnPlace; extern s32 getPlayerPad__2npFQ2_2np12GW_PLAYER_ID(s32);
static s32 stripTurn(u8 *o,s32 player){         // 1 if the page had to change
    g_turnPlayer=player;
    s32 k=stripFind(o); if(k<0) return 0;
    for(s32 i=0;i<g_strip[k].n;i++) if(g_strip[k].id[i]==player){ g_turnPlace=i; if(i/4==g_strip[k].page) return 0; stripPage(k,i/4); *(s32*)(o+0xb4)=player; return 1; }
    return 0; }
void hook_in__Q2_2np14LytPlayerOrderFb(u8 *o,s32 se){ stripTurn(o,*(s32*)(o+0xb4)); orig_in__Q2_2np14LytPlayerOrderFb(o,se); }

// "Miracle" screen: colour frame behind the player's face (table used through nexpy_8p.edit); player -1 shows everybody, four at most.
const char *const miibase8[8]={"miibase_1p^q.bflim","miibase_2p^q.bflim","miibase_3p^q.bflim","miibase_4p^q.bflim","miibase_1p^q.bflim","miibase_2p^q.bflim","miibase_3p^q.bflim","miibase_4p^q.bflim"};
extern void orig_update_main__Q2_2np14TaskGetMiracleFv(u8*);
void hook_update_main__Q2_2np14TaskGetMiracleFv(u8 *t){ s32 n=getPlayerNum__2npFv(), all=n>4&&*(s32*)(t+0x54)==-1;
    if(all) setPlayerNum__2npFi(4); orig_update_main__Q2_2np14TaskGetMiracleFv(t); if(all) setPlayerNum__2npFi(n); }

// Texts for more than four players. The box beside the host (pink hat) holds three lines of about 1190 font units: check with tools/textwidth.py.
//  Labels starting with "w8_" are made here, the rest comes from the game's message files.
//   w8_order       turn order list, no words needed
//   w8_021_N/022_N "last place" messages: the game's own three-name text with the extra names added, so it fits every language
typedef unsigned short u16;
#ifdef AUTOBOOT
static s32 g_hold;             // tests: no automatic key presses for this many frames, so that a picture shows the text
#define SHOWTEXT(...) (g_hold=360,TRACE(__VA_ARGS__))
#else
#define SHOWTEXT(...)
#endif
#define GETTEXT(p) p##__CPR60__getText__15NdModMessStudioFPCcPQ2_J9J8TextInfo
extern const u16 *GETTEXT(orig_)(void*,const char*,u32*);
static u16 g_textRing[4][512]; static u32 g_textNext;                          // several boxes can hold a text at once
extern void *NDGS_MAIN__Fv(void); extern s32 getLanguageId__9NdSysMainCFv(void*);
static const char *const remote_text[12][6]={                 // by console language: 0 ja, 1 en, 2 fr, 3 de, 4 it, 5 es, 6 zh, 7 ko, 8 nl, 9 pt, 10 ru, 11 tw
#define EN {"Next up! Take your controllers:`Wii Remote ","@ is in place ~ and rolls\n^ dice!`\nPress A on Wii Remote |.","Player ^:","Players ^ to |:","\npick a Mii!","\nall ready?"}
#define FR {"\300 vous ! Prenez vos manettes :`T\351l\351" "commande Wii ","@ est \340 la place ~ et lance\n^ d\351s !`\nAppuyez sur A (t\351l\351" "commande Wii |).","Joueur ^ :","Joueurs ^ \340 | :","\nchoix du Mii !","\ntout est pr\352t ?"}
#define ES {"\241Os toca! Coged los mandos:`Mando de Wii ","@ va en el puesto ~ y tira\n^ dados.`\nPulsa A en el mando de Wii |.","Jugador ^:","Jugadores ^ a |:","\n\241" "a elegir Mii!","\n\277todo listo?"}
    EN,EN,FR,
    {"Ihr seid dran! Nehmt die Controller:`Wii-Fernbedienung ","@ ist auf Platz ~ und wirft\n^ W\374rfel!`\nDr\374" "cke A auf Wii-Fernbedienung |.","Spieler ^:","Spieler ^ bis |:","\nMii ausw\344hlen!","\nalles bereit?"},
    {"Tocca a voi! Prendete i controller:`Telecomando Wii ","@ \350 al posto ~ e tira\n^ dadi!`\nPremi A sul telecomando Wii |.","Giocatore ^:","Giocatori da ^ a |:","\nscegliere il Mii!","\ntutto pronto?"},
    ES,EN,EN,
    {"Jullie beurt! Neem de controllers:`Controller ","@ staat op plaats ~ en gooit\n^ dobbelstenen!`\nDruk op A op Wii-afstandsbediening |.","Speler ^:","Spelers ^ t/m |:","\nkies een Mii!","\nalles klaar?"},
    {"\311 a vossa vez! Peguem nos comandos:`Comando Wii ","@ est\341 no lugar ~ e lan\347" "a\n^ dados!`\nPrima A no Comando Wii |.","Jogador ^:","Jogadores ^ a |:","\nescolher Mii!","\ntudo pronto?"},EN,EN};
static s32 g_menuStage,g_menuTotal;                    // 1 while the menu collects players 5-8; number of people chosen (0 = not chosen yet)
static const char *const *words(void){ u32 l=getLanguageId__9NdSysMainCFv(NDGS_MAIN__Fv()); return remote_text[l<12?l:1]; }
static const u16 RED[6]={0xe,0,3,4,0xe61e,0x1eff}, INK[6]={0xe,0,3,4,0x3232,0x32ff}, PINK[6]={0xe,0,3,4,0xff00,0xfeff};      // colour tags
static u16 *put(u16 *o,const u16 *s,s32 n){ while(n--) *o++=*s++; return o; }
static u16 *putName(u16 *o,s32 i,s32 num){                     // "1 Name" in the game's name colour
    if(num){ *o++='1'+i; *o++=' '; } o=put(o,RED,6); *o++='['; *o++='n'; *o++='0'+i; *o++=']'; return put(o,INK,6); }
static u16 *putDice(u16 *o,s32 d){                             // number of dice in the game's pink
    o=put(o,PINK,6); if(d>9) *o++='1'; *o++='0'+d%10; return put(o,INK,6); }
static u16 *ascii(u16 *o,const char *t){                       // @ = first name of the message
    for(;*t;t++) if(*t=='@') o=putName(o,0,0); else *o++=(u8)*t; return o; }
// "Take your controllers": one line per human of the group that plays next, with the remote (slot = remote) or the GamePad.
extern u32 getPlayerMii__2npFQ2_2np12GW_PLAYER_ID(s32); extern void getAdditionalInfo__Q2_2np3fflSFUiP17FFLAdditionalInfo(u32,void*);
extern const u16 *getName__Q2_2np3fflSFUiPC17FFLAdditionalInfo(u32,const void*);
// A Mii name has at most 10 letters, but guests can have more: "Convidado A".
static u16 *putMii(u16 *o,u32 id,const u16 *ink){
    static u32 info[64]; getAdditionalInfo__Q2_2np3fflSFUiP17FFLAdditionalInfo(id,info); o=put(o,ink,6);
    const u16 *n=getName__Q2_2np3fflSFUiPC17FFLAdditionalInfo(id,info); for(s32 k=0;n&&k<14&&n[k];k++) *o++=n[k];
    return put(o,INK,6); }
static u16 *putNum(u16 *o,s32 v){ if(v>99) *o++='0'+v/100%10; if(v>9) *o++='0'+v/10%10; *o++='0'+v%10; return o; }
static u16 *putTable(u16 *o,const char *t){                    // the same for a table: with points, and below those who wait
    const char *w; u32 in=0;
    for(;*t!='`';t++) *o++=(u8)*t;
    for(s32 s=0;s<4;s++){ s32 p=T.slot[T.table][s]; in|=1u<<p; *o++='\n';
        if(!COM(T.rec+p*REC)){ for(w=t+1;*w;w++) *o++=(u8)*w; *o++='1'+(LIVE(s)[R_PAD]&3); *o++=':'; *o++=' '; }
        o=putMii(o,*(u32*)(T.rec+p*REC),RED); *o++=' '; *o++=' '; o=putNum(o,tablePoints(p)); }
    *o++='\n';
    for(s32 p=0,k=0;p<8;p++) if(!(in>>p&1)){ *o++=k&1?' ':'\n'; if(k++&1){ *o++=' '; *o++=' '; *o++=' '; } o=putMii(o,*(u32*)(T.rec+p*REC),INK); *o++=' '; *o++=' '; o=putNum(o,tablePoints(p)); }
    return o; }
static u16 *putGroup(u16 *o,const char *t){
    const char *w; if(T.on) return putTable(o,t);
    for(;*t!='`';t++) *o++=(u8)*t;
    for(s32 s=0;s<4;s++) if(!getPlayerCom__2npFQ2_2np12GW_PLAYER_ID(s)&&!(H.on&&H.duel&&s>1)){
        *o++='\n'; if(H.slot[H.heat][s]==H.solo) for(w="GamePad";*w;w++) *o++=(u8)*w; else { for(w=t+1;*w;w++) *o++=(u8)*w; *o++='1'+(LIVE(s)[R_PAD]&3); }
        *o++=':'; *o++=' '; o=putMii(o,getPlayerMii__2npFQ2_2np12GW_PLAYER_ID(s),RED); *o++=' '; *o++='('; *o++='1'+H.slot[H.heat][s]; *o++=')'; }      // number on the shirt
    return o; }
// Events with more names than a box can hold: last place (who, what happens), rivals (announcement, they won).
#define EN2 {"I've got good news for everyone\nin last place!","@ rolls, and everyone in\nlast place moves ahead that many spaces!","If the rivals win the minigame, each of\nthem gets to roll 2 dice and move ahead.","The rivals won! Each of them gets to\nroll 2 dice and move ahead."}
#define FR2 {"J'ai une bonne nouvelle pour tous les\nderniers !","@ lance le d\351, et tous les\nderniers avancent d'autant !","Si les rivaux gagnent, chacun d'eux\nlance 2 d\351s et avance.","Les rivaux ont gagn\351 ! Chacun lance\n2 d\351s et avance."}
#define ES2 {"\241" "Buenas noticias para todos los que van\nen \372ltimo lugar!","@ tira el dado y todos los\n\372ltimos avanzan esas casillas.","Si ganan los rivales, cada uno tirar\341\n2 dados y avanzar\341.","\241Han ganado los rivales! Cada uno tira\n2 dados y avanza."}
static const char *const ev_text[12][4]={EN2,EN2,FR2,
    {"Gute Neuigkeiten f\374r alle auf dem\nletzten Platz!","@ w\374rfelt, und alle Letzten\nziehen so viele Felder vor!","Wenn die Rivalen gewinnen, w\374rfelt jeder\nvon ihnen mit 2 W\374rfeln und zieht vor.","Die Rivalen haben gewonnen! Jeder w\374rfelt\nmit 2 W\374rfeln und zieht vor."},
    {"Buone notizie per tutti gli ultimi\nin classifica!","@ tira il dado e tutti gli\nultimi avanzano di altrettante caselle!","Se vincono i rivali, ognuno di loro\ntira 2 dadi e avanza.","Hanno vinto i rivali! Ognuno tira\n2 dadi e avanza."},
    ES2,EN2,EN2,
    {"Goed nieuws voor iedereen op de\nlaatste plaats!","@ gooit, en iedereen op de laatste\nplaats gaat zoveel vakjes vooruit!","Als de rivalen winnen, gooit elk van\nhen 2 dobbelstenen en gaat vooruit.","De rivalen hebben gewonnen! Elk gooit\n2 dobbelstenen en gaat vooruit."},
    {"Boas not\355cias para todos os que est\343o\nem \372ltimo lugar!","@ lan\347" "a o dado e todos os\n\372ltimos avan\347" "am essas casas!","Se os rivais ganharem, cada um deles\nlan\347" "a 2 dados e avan\347" "a.","Os rivais ganharam! Cada um lan\347" "a\n2 dados e avan\347" "a."},EN2,EN2};
static const char *const *evWords(void){ u32 l=getLanguageId__9NdSysMainCFv(NDGS_MAIN__Fv()); return ev_text[l<12?l:1]; }
// The Balldozer: before the minigame, who drops how many balls (two forms), the first four level, five or more winners.
static const char *const ball_text[12][6]={
    {"Minigame time! 1st and 2nd get 4 balls,\n3rd and 4th get 3, 5th and 6th get 2,\n7th and 8th get 1.","@ finished in place ~\nand gets to drop ^ balls!","@ finished in place ~\nand gets to drop 1 ball.","The four leaders all have [0] points!\nIt's anyone's game now...","The winners, with [0] points each:","In fourth place is @,\n[3] points behind the leader."},
    {"Minigame time! 1st and 2nd get 4 balls,\n3rd and 4th get 3, 5th and 6th get 2,\n7th and 8th get 1.","@ finished in place ~\nand gets to drop ^ balls!","@ finished in place ~\nand gets to drop 1 ball.","The four leaders all have [0] points!\nIt's anyone's game now...","The winners, with [0] points each:","In fourth place is @,\n[3] points behind the leader."},
    {"Place au mini-jeu ! 1er et 2e : 4 boules,\n3e et 4e : 3 boules, 5e et 6e : 2 boules,\n7e et 8e : 1 boule.","@ termine \340 la place ~\net peut l\342""cher ^ boules !","@ termine \340 la place ~\net peut l\342""cher 1 boule.","Les quatre premiers ont tous [0] points !\nTout reste possible...","Les gagnants, avec [0] points chacun :","@ est \340 la 4e place,\n\340 [3] points du premier."},
    {"Zeit f\374""r ein Minispiel! Platz 1 und 2:\n4 Kugeln, Platz 3 und 4: 3 Kugeln,\nPlatz 5 und 6: 2, Platz 7 und 8: 1.","@ belegt Platz ~\nund darf ^ Kugeln fallen lassen!","@ belegt Platz ~\nund darf 1 Kugel fallen lassen.","Die vier F\374hrenden haben je [0] Punkte!\nNoch ist alles offen...","Es gewinnen mit je [0] Punkten:","Auf Platz 4 liegt @,\n[3] Punkte hinter der Spitze."},
    {"\310"" ora di un minigioco! 1\260"" e 2\260"" posto:\n4 palline, 3\260"" e 4\260"": 3 palline,\n5\260"" e 6\260"": 2 palline, 7\260"" e 8\260"": 1 pallina.","@ \350 al posto ~\ne pu\362 far cadere ^ palline!","@ \350 al posto ~\ne pu\362 far cadere 1 pallina.","I primi quattro hanno tutti [0] punti!\nTutto \350 ancora possibile...","Vincono con [0] punti a testa:","Al quarto posto c'\350 @,\na [3] punti dalla vetta."},
    {"\241Hora de un minijuego! 1.\272 y 2.\272: 4 bolas,\n3.\272 y 4.\272: 3 bolas, 5.\272 y 6.\272: 2 bolas,\n7.\272 y 8.\272: 1 bola.","\241@ ha quedado en el puesto ~\ny puede soltar ^ bolas!","@ ha quedado en el puesto ~\ny puede soltar 1 bola.","\241Los cuatro primeros tienen [0] puntos!\nTodo puede pasar...","Ganan, con [0] puntos cada uno:","En cuarto lugar est\341 @,\na [3] puntos de la cabeza."},
    {"Minigame time! 1st and 2nd get 4 balls,\n3rd and 4th get 3, 5th and 6th get 2,\n7th and 8th get 1.","@ finished in place ~\nand gets to drop ^ balls!","@ finished in place ~\nand gets to drop 1 ball.","The four leaders all have [0] points!\nIt's anyone's game now...","The winners, with [0] points each:","In fourth place is @,\n[3] points behind the leader."},
    {"Minigame time! 1st and 2nd get 4 balls,\n3rd and 4th get 3, 5th and 6th get 2,\n7th and 8th get 1.","@ finished in place ~\nand gets to drop ^ balls!","@ finished in place ~\nand gets to drop 1 ball.","The four leaders all have [0] points!\nIt's anyone's game now...","The winners, with [0] points each:","In fourth place is @,\n[3] points behind the leader."},
    {"Tijd voor een minigame! 1e en 2e plaats:\n4 ballen, 3e en 4e: 3 ballen,\n5e en 6e: 2 ballen, 7e en 8e: 1 bal.","@ eindigt op plaats ~\nen mag ^ ballen laten vallen!","@ eindigt op plaats ~\nen mag 1 bal laten vallen.","De vier koplopers hebben elk [0] punten!\nAlles is nog mogelijk...","De winnaars, met elk [0] punten:","Op de vierde plaats staat @,\n[3] punten achter de koploper."},
    {"Hora de um minijogo! 1.\272"" e 2.\272"" lugar:\n4 bolas, 3.\272"" e 4.\272"": 3 bolas,\n5.\272"" e 6.\272"": 2 bolas, 7.\272"" e 8.\272"": 1 bola.","@ ficou no lugar ~\ne vai poder largar ^ bolas!","@ ficou no lugar ~\ne vai poder largar 1 bola.","Os quatro primeiros t\352m [0] pontos cada!\nA competi\347\343o est\341 renhida!","A vit\363ria \351 de quem tem [0] pontos:","Em quarto lugar est\341 @,\na [3] pontos da lideran\347""a."},
    {"Minigame time! 1st and 2nd get 4 balls,\n3rd and 4th get 3, 5th and 6th get 2,\n7th and 8th get 1.","@ finished in place ~\nand gets to drop ^ balls!","@ finished in place ~\nand gets to drop 1 ball.","The four leaders all have [0] points!\nIt's anyone's game now...","The winners, with [0] points each:","In fourth place is @,\n[3] points behind the leader."},
    {"Minigame time! 1st and 2nd get 4 balls,\n3rd and 4th get 3, 5th and 6th get 2,\n7th and 8th get 1.","@ finished in place ~\nand gets to drop ^ balls!","@ finished in place ~\nand gets to drop 1 ball.","The four leaders all have [0] points!\nIt's anyone's game now...","The winners, with [0] points each:","In fourth place is @,\n[3] points behind the leader."},
};
// GamePad Island: the minigame for the number of spaces.
static const char *const island_text[12]={
    "Minigame time! Next turn, 1st and 2nd\nplace move 5 spaces, 3rd and 4th move 3,\n5th and 6th move 2, 7th and 8th move 1.",
    "Minigame time! Next turn, 1st and 2nd\nplace move 5 spaces, 3rd and 4th move 3,\n5th and 6th move 2, 7th and 8th move 1.",
    "Place au mini-jeu ! Au prochain tour :\n1er et 2e : 5 cases, 3e et 4e : 3 cases,\n5e et 6e : 2 cases, 7e et 8e : 1 case.",
    "Minispiel-Zeit! Im n\344""chsten Zug ziehen\nPlatz 1 und 2: 5 Felder, Platz 3 und 4: 3,\nPlatz 5 und 6: 2, Platz 7 und 8: 1.",
    "\310"" il momento del minigioco! Al prossimo\nturno: 1\260"" e 2\260"" posto 5 caselle,\n3\260"" e 4\260"": 3, 5\260"" e 6\260"": 2, 7\260"" e 8\260"": 1.",
    "\241""Hora de un minijuego! Casillas en la\npr\363""xima ronda: 1.\272"" y 2.\272"": 5, 3.\272"" y 4.\272"": 3,\n5.\272"" y 6.\272"": 2, 7.\272"" y 8.\272"": 1.",
    "Minigame time! Next turn, 1st and 2nd\nplace move 5 spaces, 3rd and 4th move 3,\n5th and 6th move 2, 7th and 8th move 1.",
    "Minigame time! Next turn, 1st and 2nd\nplace move 5 spaces, 3rd and 4th move 3,\n5th and 6th move 2, 7th and 8th move 1.",
    "Tijd voor een minigame! Volgende beurt:\n1e en 2e plaats 5 vakjes, 3e en 4e: 3,\n5e en 6e: 2, 7e en 8e: 1.",
    "\311"" hora de um minijogo! Na pr\363""xima vez,\n1.\272"" e 2.\272"" lugar avan\347""am 5 casas,\n3.\272"" e 4.\272"": 3, 5.\272"" e 6.\272"": 2, 7.\272"" e 8.\272"": 1.",
    "Minigame time! Next turn, 1st and 2nd\nplace move 5 spaces, 3rd and 4th move 3,\n5th and 6th move 2, 7th and 8th move 1.",
    "Minigame time! Next turn, 1st and 2nd\nplace move 5 spaces, 3rd and 4th move 3,\n5th and 6th move 2, 7th and 8th move 1.",
};
static u16 *ballText(u16 *o,const char *l,s32 n){            // w8_s, w8_b<turn>, w8_v<winners>
    u32 lang=getLanguageId__9NdSysMainCFv(NDGS_MAIN__Fv()); const char *const *w=ball_text[lang<12?lang:1]; s32 v=l[4]-'0';
    SHOWTEXT("ball text %s\n",l); if(l[3]=='s') return ascii(o,w[0]);
    if(l[3]=='v'){ if(v<7) o=ascii(o,w[4]);            // three names in a line, three lines: with seven or eight no room for the title
        for(s32 i=0;i<v&&i<n;i++){ if(i%3){ *o++=' '; *o++=' '; } else if(i||v<7) *o++='\n'; o=putName(o,i,0); } return o; }
    for(const char *c=w[v/2==3?2:1];*c;c++) switch(*c){ case '@': o=putName(o,0,0); break; case '~': *o++='1'+v; break; case '^': o=putDice(o,4-v/2); break; default: *o++=(u8)*c; }
    return o; }
const u16 *GETTEXT(hook_)(void *ms,const char *label,u32 *info){
    u16 *g_text=g_textRing[g_textNext++&3], *o=g_text; const u16 *t; s32 n=getPlayerNum__2npFv(),i;
    if(!label) return 0;
    if(g_menuTotal>4&&label[0]=='m'){             // more than four people: the menu's screens run twice, say who is meant
        s32 g=!strcmp(label,"menu_titlebar_guide_003")?4:!strcmp(label,"menu_titlebar_guide_007")?5:0,a=g_menuStage?5:1,b=g_menuStage?g_menuTotal:4;
        if(g){ GETTEXT(orig_)(ms,label,info); for(const char *c=words()[a==b?2:3];*c;c++) *o++=*c=='^'?'0'+a:*c=='|'?'0'+b:(u8)*c; o=ascii(o,words()[g]); goto own; } }
    if(label[0]=='w'&&label[1]=='8'&&label[2]=='_'&&label[3]=='n'){          // w8_n<number>: the game's own "2 players" with another number
        t=GETTEXT(orig_)(ms,"menu_btn_persons_02",info); if(!t) return t;
        for(i=0;i<60&&t[i];i++) *o++=t[i]=='2'?label[4]:t[i];
        goto own; }
    if(label[0]=='w'&&label[1]=='8'&&label[2]=='_'&&(label[3]=='s'||label[3]=='b'||label[3]=='v')){ GETTEXT(orig_)(ms,"npg009_tv_ballcount_00_a",info); o=ballText(o,label,n); goto own; }
    if(n>4&&!strcmp(label,"npg009_intermission_03_a")){ GETTEXT(orig_)(ms,label,info); u32 l=getLanguageId__9NdSysMainCFv(NDGS_MAIN__Fv());   // "last place" is fourth here
        for(const char *c=ball_text[l<12?l:1][5];*c;c++) if(*c=='@') o=putName(o,8,0); else *o++=(u8)*c; goto own; }
    if(n>4&&!strcmp(label,"npg001_ev204_001a")){ SHOWTEXT("text for the spaces\n"); GETTEXT(orig_)(ms,label,info); u32 l=getLanguageId__9NdSysMainCFv(NDGS_MAIN__Fv()); o=ascii(o,island_text[l<12?l:1]); goto own; }
    if(g_lead&&!strcmp(label,"npg009_intermission_00_d")){ GETTEXT(orig_)(ms,label,info); u32 l=getLanguageId__9NdSysMainCFv(NDGS_MAIN__Fv()); o=ascii(o,ball_text[l<12?l:1][3]); goto own; }
    if(label[0]!='w'||label[1]!='8'||label[2]!='_'){
        if(n>4&&(!strcmp(label,"npg027_016")||!strcmp(label,"npg027_019"))){ GETTEXT(orig_)(ms,label,info); o=ascii(o,evWords()[label[9]=='6'?2:3]); goto own; }
        t=GETTEXT(orig_)(ms,label,info);
        for(i=0;i<11;i++) if(label[i]!="npg027_011_"[i]) return t;
        if(!t||n<=4) return t;                                                 // "X is in N-th place, roll": the game only knows four places
        s32 pad=getPlayerPad__2npFQ2_2np12GW_PLAYER_ID(g_turnPlayer),com=getPlayerCom__2npFQ2_2np12GW_PLAYER_ID(g_turnPlayer);
        for(const char *c=words()[1];*c&&!(*c=='`'&&(com||(u32)pad>3));c++) switch(*c){
            case '@': o=putName(o,0,0); break; case '~': *o++='1'+g_turnPlace; break; case '|': *o++='1'+pad; break; case '`': break;
            case '^': o=putDice(o,label[11]=='1'?10:label[11]=='2'?7:label[11]=='3'?4:2); break; default: *o++=(u8)*c; }
        goto own; }
    if(label[3]=='p'){ if(info){ for(i=1;i<10;i++) info[i]=0; info[0]=(u32)ms; info[4]=0xffffffff; ((u8*)info)[0x1e]=0xff; } o=putGroup(o,words()[0]); }
    else     if(label[3]=='o'){ GETTEXT(orig_)(ms,"npg027_010_for4",info);
        SHOWTEXT("order text\n"); for(i=0;i<n;i++){ o=putName(o,i,1); if(i==2||i==5) *o++='\n'; else if(i+1<n) *o++=' '; } }
    else { s32 b22=label[5]=='2'&&label[4]=='2'; if(label[7]-'0'>=n) return GETTEXT(orig_)(ms,b22?"npg027_022_for4":"npg027_021_for4",info);
        GETTEXT(orig_)(ms,b22?"npg027_022_for3":"npg027_021_for3",info); o=ascii(o,evWords()[b22]); }
own:
    if(o>g_text&&o[-1]) *o++=0;
    if(info){ info[2]=(u32)g_text; info[3]=(u32)((u8*)o-(u8*)g_text); }
    return g_text;
}

// "Take over the remotes": before each heat the instruction scene shows this box, as soon as it has faded in. It runs inside the
// scene's own process, so waiting here is the same as waiting in the scene. Any remote of the group closes it; a group of CPUs has none.
extern s32 gFiber___12NdProcessMan[]; extern void sleepV__9NdProcessFv(void*);            // [2] = process being run
extern void *createInstance__Q2_2np14TaskMessageBoxSFv(void); extern void *getMessLayoutText__Q2_2np14TaskMessageBoxFv(void*);
extern void __CPR85__setup__Q2_2np14TaskMessageBoxFQ3_2npJ13J4TYPEQ3_2npJ13J5INPUT(void*,s32,s32); extern void setBoxSize__Q2_2np14TaskMessageBoxFRCfT1(void*,const float*,const float*);
extern void setPriority__Q2_2np14TaskMessageBoxFi(void*,s32); extern void setMessLabel__Q2_2np10LayoutTextFPCc(void*,const char*);
extern void *NDGS_TASK__Fv(void); extern void addTask__9NdSysTaskFRCUcT1P10NdTaskBase(void*,const u8*,const u8*,void*);
extern void start__Q2_2np14TaskMessageBoxFv(void*); extern s32 isEnd__Q2_2np14TaskMessageBoxCFv(void*); extern void kill__10NdTaskBaseFv(void*);
extern void *kpad__2npFi(s32); extern u32 getTrig__6NdKPadCFv(void*); extern s32 getPlayerCom__2npFQ2_2np12GW_PLAYER_ID(s32);
static s32 g_asking,g_askTime;
extern s32 orig_checkInput__Q2_2np14TaskMessageBoxFv(void*);
s32 hook_checkInput__Q2_2np14TaskMessageBoxFv(void *b){ s32 pad;
    if(!g_asking) return orig_checkInput__Q2_2np14TaskMessageBoxFv(b);
#if defined(AUTOBOOT)&&!defined(MANUAL)
    if(++g_askTime>120) return 1;
#endif
    for(s32 s=0;s<4;s++) if(!getPlayerCom__2npFQ2_2np12GW_PLAYER_ID(s)&&(u32)(pad=getPlayerPad__2npFQ2_2np12GW_PLAYER_ID(s))<4&&(getTrig__6NdKPadCFv(kpad__2npFi(pad))&0x800)) return 1;
    return 0; }
static void *boxOpen(const char *label){
    void *b=createInstance__Q2_2np14TaskMessageBoxSFv(); if(!b) return 0;
    float w=1100,h=T.on?600:440; u8 one=1,zero=0;
    __CPR85__setup__Q2_2np14TaskMessageBoxFQ3_2npJ13J4TYPEQ3_2npJ13J5INPUT(b,0,1); setBoxSize__Q2_2np14TaskMessageBoxFRCfT1(b,&w,&h); setPriority__Q2_2np14TaskMessageBoxFi(b,0x4000);
    setMessLabel__Q2_2np10LayoutTextFPCc(getMessLayoutText__Q2_2np14TaskMessageBoxFv(b),label);
    addTask__9NdSysTaskFRCUcT1P10NdTaskBase(NDGS_TASK__Fv(),&one,&zero,b); start__Q2_2np14TaskMessageBoxFv(b); return b; }
static void askRemotes(void){
    s32 human=0; for(s32 s=0;s<4;s++) human|=!getPlayerCom__2npFQ2_2np12GW_PLAYER_ID(s)&&!(H.on&&H.duel&&s>1);
#ifdef AUTOBOOT
    human=1;
#endif
    void *p=(void*)gFiber___12NdProcessMan[2],*b; if(!human||!p) return;
    g_asking=1; g_askTime=0; TRACE("remotes to group %d\n",H.heat+1);
    if(!(b=boxOpen("w8_pass"))){ g_asking=0; return; }
    while(!isEnd__Q2_2np14TaskMessageBoxCFv(b)) sleepV__9NdProcessFv(p);
    kill__10NdTaskBaseFv(b); g_asking=0; TRACE("remotes taken\n"); }
extern void orig_fadeIn__2npFbf(s32,float);
void hook_fadeIn__2npFbf(s32 wait,float t){
    orig_fadeIn__2npFbf(wait,t); const char *m=(const char*)*(u32*)((u8*)NDGS_RPLMODULE__Fv()+0x6e0);
    if(T.on&&T.hold&&!g_asking&&m&&!strcmp(m,"npg003")){ if(T.ask) askRemotes(); T.hold=0; return; }
    if(!H.on||g_asking||g_askHeat==H.heat||!m||strcmp(m,"nmginst")) return;
    g_askHeat=H.heat; askRemotes(); }

// Eight players from the menu (see menu_8p.c): with more than four people the menu's Mii screens run twice, for players 1-4 and then for players 5-8.
extern s32 getComRandMiiID__Q2_2np3fflSFQ2_2np15GW_COM_LEVEL_ID(s32);
static u8 g_first[4*REC];
// The player count screen with eight buttons in two columns. The layout has 11 buttons (1-4, 2-4, 1-2, 3-4 players), the game shows one set at a time;
// here 1-4 keep theirs and 5-8 borrow four others. Their place and size are put back for boards with four players.
extern u8 *findPane__Q2_2np6LayoutFPCc(void*,const char*); extern void setDispPane__Q2_2np6LayoutFPCcb(void*,const char*,s32), setPaneTexMap__Q2_2np6LayoutFPCcT1i(void*,const char*,const char*,s32);
static const u8 btn8[8][5]={{0,0,1,0,1},{0,1,3,1,2},{0,2,5,3,3},{0,3,7,6,4},{1,1,19,12,3},{3,0,13,22,3},{1,2,21,15,4},{3,1,15,25,4}};       // set, button, window, first figure, figures
static float g_pane[64][4]; static s32 g_paneKept,g_paneNext;
static void place(void *l,const char *name,s32 on,float x,float y,float w,float h){
    u8 *p=findPane__Q2_2np6LayoutFPCc(l,name); float *k=g_pane[g_paneNext++&63]; if(!p) return;
    float *pos=(float*)(p+0x1c),*size=(float*)(p+0x3c); if(!g_paneKept){ k[0]=pos[0]; k[1]=pos[1]; k[2]=size[0]; k[3]=size[1]; }
    pos[0]=on?x:k[0]; pos[1]=on?y:k[1]; size[0]=on?w:k[2]; size[1]=on?h:k[3]; }
static void buttons8(void *l,s32 on){
    if(!on&&!g_paneKept) return;
    s32 up=on==2?55:0;
    g_paneNext=0; setDispPane__Q2_2np6LayoutFPCcb(l,"x_Bd_1_0",!on);
    if(on) { setDispPane__Q2_2np6LayoutFPCcb(l,"Null_all_1",1); setDispPane__Q2_2np6LayoutFPCcb(l,"Null_all_3",1); }
    for(s32 n=1;n<=8;n++){
        const u8 *b=btn8[n-1]; char bd[]="x_Bd_0_0",win[]="x_win_0_0",over[]="Window_00",text[]="x_text0_0",face[]="x_rule_player_00";
        bd[5]=win[6]=text[6]='0'+b[0]; bd[7]=win[8]=text[8]='0'+b[1]; over[7]='0'+b[2]/10; over[8]='0'+b[2]%10;
        place(l,bd,on,n>4?-90:-406,166-110*((n-1)&3)+(n>4?0:up),308,110);       // without "1 player": the left three in the middle
         place(l,win,on,0,0,296,102); place(l,over,on,0,0,296,102); place(l,text,on,0,20,180,80);
        for(s32 i=0,left=n;i<b[4];i++){                                       // 5-8: figures in pairs, an odd one last
            s32 two=n>4&&left>1; float at=(n-left)-(n-1)*.5f+(two?.5f:0); face[14]='0'+(b[3]+i)/10; face[15]='0'+(b[3]+i)%10; left-=two?2:1;
            place(l,face,on,at*30.7f,-43,(two?126:62)*.48f,78*.48f); if(n>4) setPaneTexMap__Q2_2np6LayoutFPCcT1i(l,face,on&&two?"w8_two":"rule_player^q.bflim",0); } }
    g_paneKept=1; }
s32 menu8(s32 cmd,s32 v){
    if(cmd==0) return g_menuStage;
    if(cmd==1){ g_menuStage=g_menuTotal=0; if(getPlayerNum__2npFv()>4) setPlayerNum__2npFi(4); return 0; }                         // the player count is asked (again)
    if(cmd==2){ memcpy(g_first,LIVE(0),sizeof g_first); g_menuStage=1; TRACE("menu: players 1-4 stored\n"); return 1; }            // players 1-4 are ready
    if(cmd==4) return g_menuTotal=v;
    if(cmd==5) return g_menuTotal;
    if(cmd==6||cmd==7){ buttons8((void*)v,cmd==6); return 0; }
    if(cmd==8){ buttons8((void*)v,2); setDispPane__Q2_2np6LayoutFPCcb((void*)v,"x_Bd_0_0",0); return 0; }
    if(cmd==3&&g_menuStage==1){                                               // start: second group to slots 4-7, first group back
        memcpy(LIVE(4),LIVE(0),4*REC); memcpy(LIVE(0),g_first,sizeof g_first); setPlayerNum__2npFi(v?g_menuTotal:8);     // v: no CPU players on the board, only the people
        for(s32 i=g_menuTotal;v&&i<8;i++){ setPlayerCom__2npFQ2_2np12GW_PLAYER_IDb(i,1); setPlayerComLevel__2npFQ2_2np12GW_PLAYER_IDQ2_2np15GW_COM_LEVEL_ID(i,LIVE(0)[4]); LIVE(i)[0]=LIVE(0)[0]; }
        g_menuStage=g_menuTotal=0;
        for(s32 i=0;i<64;i++) g_met[0][i]=0;
        for(s32 i=0;i<8;i++){ LIVE(i)[3]=LIVE(i)[5]=i; if(i>3&&(u32)LIVE(i)[R_PAD]>3) LIVE(i)[R_PAD]=i&3; }
        for(s32 i=1;i<8;i++) if(getPlayerCom__2npFQ2_2np12GW_PLAYER_ID(i)) for(s32 k=0;k<60;k++){               // CPU players: no Mii twice
            s32 dup=0; for(s32 j=0;j<8;j++) dup|=j!=i&&LIVE(j)[0]==LIVE(i)[0]; if(!dup) break;
            LIVE(i)[0]=getComRandMiiID__Q2_2np3fflSFQ2_2np15GW_COM_LEVEL_ID(LIVE(i)[4]); }
        TRACE("menu: %d players\n",getPlayerNum__2npFv()); }
    return 0; }

// Boards and menu do not import everything needed, so extra calls go through setPlayerOrder: id 0x100|i sets the board rank, 0x200|cmd is menu8.
extern void orig_setPlayerOrder__2npFQ2_2np12GW_PLAYER_IDQ2_2np8GW_ORDER(s32,s32);
extern void setPlayerNpgRank__2npFQ2_2np12GW_PLAYER_IDi(s32,s32);
s32 hook_setPlayerOrder__2npFQ2_2np12GW_PLAYER_IDQ2_2np8GW_ORDER(s32 id,s32 v){
    if(id>=0x200) return menu8(id&15,v);
    if(id>=0x100) setPlayerNpgRank__2npFQ2_2np12GW_PLAYER_IDi(id&7,v); else orig_setPlayerOrder__2npFQ2_2np12GW_PLAYER_IDQ2_2np8GW_ORDER(id,v);
    return 0; }

#ifdef AUTOBOOT            // test builds only: once the title screen is up, start a CPU-only Highway Rollers game
extern void *NDGS_RPLMODULE__Fv(void);
extern void setMainRule__2npFQ2_2np11GW_MAINRULE(s32);
extern void on__Q2_2np4flagFQ3_2np4flag4FLAG(s32);
extern void deleteNPGWorkAreaAll__2npFv(void);
#ifdef UNATTENDED
#define GOON 1          // also press through the results
#else
#define GOON 0
#endif
#ifndef PRESS
#define PRESS 40        // frames between two automatic A presses
#endif
#ifndef ALLCOM
#define ALLCOM 0        // 1: player 1 is a CPU on the board too
#endif
#ifdef TOUCH                    // boards played on the GamePad: press A and touch the screen now and then, at changing places
static s32 g_frames,g_tick;
extern void orig_update__6NdVPadFv(u8*);
void hook_update__6NdVPadFv(u8 *v){
    orig_update__6NdVPadFv(v); if(g_frames>=0||g_tick<200||g_hold||(g_seatNum&&!GOON)) return;
    s32 k=g_tick&7,on=k<4,q=(g_tick>>3)*7%20; unsigned short *tp=(unsigned short*)(v+0x15cc);      // 20 places, all over the screen
    *(s32*)(v+0x48)=1; *(u32*)(v+0x3c)=on?0x88000:0; *(u32*)(v+0x40)=k==0?0x88000:0; *(u32*)(v+0x44)=k==4?0x88000:0; tp[0]=160+240*(q%5); tp[1]=90+160*(q/5); tp[2]=on; tp[3]=0; }
#endif
extern void orig_update__8NdPadManFv(void*);
extern void OSReport(const char*,...); 
static s32 g_frames,g_tick;

s32 hook_chkDebugFlg__2npFi(s32 i){ return i==7; }          // skip the instruction screen's button
extern s32 vsprintf(char*,const char*,__builtin_va_list); extern void *NDGS_2D__Fv(void); extern void setBoot2dVisibility__7NdSys2DFb(void*,s32);
#ifdef LANG             // test another language
s32 hook_getLanguageId__9NdSysMainCFv(void *m){ return LANG; }
#endif
static void heapLog(const char*);
extern void GX2SetSwapInterval(u32); extern u8 *getKPad__8NdPadManFi(void*,s32);
void hook_cs_printf__Q2_2np2dbFPCce(const char *f,...){ static char b[512]; __builtin_va_list a; __builtin_va_start(a,f); vsprintf(b,f,a); __builtin_va_end(a); OSReport("[W8] %s",b); }
void hook_update__8NdPadManFv(void *self){
    orig_update__8NdPadManFv(self);
#ifdef MANUAL                // menu tests: real controller input, no auto start
#ifdef FAST
    if(++g_tick%30==1) GX2SetSwapInterval(0); return;
#endif
    if(++g_tick%30==1) GX2SetSwapInterval(1); return;
#endif
    if(g_frames<0){ g_tick++; if(g_hold) g_hold--;                    // game running: hide the boot picture, press A on all four remotes, no frame limit
        if(g_tick==1){ setBoot2dVisibility__7NdSys2DFb(NDGS_2D__Fv(),0); }
#ifdef FAST
        if(g_tick%30==1) GX2SetSwapInterval(0);
#endif
#ifdef UNATTENDED         // long test runs: a stray key must not stop the automatic presses
        const s32 g_real=0;
#else
        static s32 g_real; for(s32 i=0;i<4;i++) g_real|=*(s32*)(getKPad__8NdPadManFi(self,i)+0x3c)!=0;    // first real key press: real input from here on
#endif
        if((g_seatNum&&!GOON)||g_real) return;           // results: real input again
        for(s32 i=0;i<4;i++){ u8 *k=getKPad__8NdPadManFi(self,i); u32 on=g_tick>200&&!g_hold&&g_tick%PRESS<4?0x800:0;
            *(s32*)(k+0x38)=0; *(u32*)(k+0x3c)=on; *(u32*)(k+0x40)=on&&g_tick%PRESS==0?on:0; *(u32*)(k+0x44)=0;
#ifdef DPAD             // also press the D-pad between two As: 1 left, 2 right, 4 down, 8 up
            if(g_tick>200&&g_tick%PRESS>=PRESS/2&&g_tick%PRESS<PRESS/2+4){ *(u32*)(k+0x3c)=DPAD; *(u32*)(k+0x40)=g_tick%PRESS==PRESS/2?DPAD:0; }
#endif
        } }
    if(g_frames<0&&g_tick%900==899) heapLog("now");
    u8 *r=NDGS_RPLMODULE__Fv();                  // +0x30 loaded module, +0x6e0 current entry (name first), +0x6e4 switch pending
    if(g_frames<0 || !r || !*(u32*)(r+0x30) || r[0x6e4] || !*(char**)(r+0x6e0) || strcmp(*(char**)(r+0x6e0),"menu") || ++g_frames<45) return;
    g_frames=-1; deleteNPGWorkAreaAll__2npFv(); setPlayerNum__2npFi(AUTOBOOT);
    for(s32 i=0;i<AUTOBOOT;i++){
        setPlayerPad__2npFQ2_2np12GW_PLAYER_IDQ2_2np9GW_PAD_ID(i,i&3);
        setPlayerCom__2npFQ2_2np12GW_PLAYER_IDb(i,ALLCOM||i!=0);
        setPlayerComLevel__2npFQ2_2np12GW_PLAYER_IDQ2_2np15GW_COM_LEVEL_ID(i,1);
        setPlayerOrder__2npFQ2_2np12GW_PLAYER_IDQ2_2np8GW_ORDER(i,i);
        setPlayerTeam__2npFQ2_2np12GW_PLAYER_IDQ2_2np10GW_TEAM_ID(i,0);
    }
#ifndef BOARD              // -DBOARD='"npg009"' -DBOARDRULE=7: another board
#define BOARD "npg027"
#define BOARDRULE 0x12
#endif
    orig_callRPL__14NdSysRPLModuleFPCciUi(r,BOARD,0,0);
    setMainRule__2npFQ2_2np11GW_MAINRULE(BOARDRULE); on__Q2_2np4flagFQ3_2np4flag4FLAG(0x6e);
}
#endif

#if defined(AUTOBOOT)||defined(FILMFIX)
// Cemu's H264DECGetImageSize reports 0x0 for the preview videos, so the game allocates empty frame buffers and the decoder writes
// over the heap (stock game too). Test builds allocate the ten frames for the largest films, 454x512 (1 vs Rivals) with a pitch of 512.
extern void *alloc__6NdHeapSFiUiT1PCcT1(s32,u32,u32,const char*,u32); extern void orig_stateReady__Q2_10NdSysMovie5MovieFv(u8*);
void hook_stateReady__Q2_10NdSysMovie5MovieFv(u8 *m){
    if(*(s32*)(m+0x10)!=2){ orig_stateReady__Q2_10NdSysMovie5MovieFv(m); return; }
    for(s32 i=0;i<10;i++) *(void**)(m+0x40+8*i)=alloc__6NdHeapSFiUiT1PCcT1(5,0x200*0x210*3/2,0x400,0,0);
    *(s32*)(m+0x10)=3; }
#endif

#ifdef RPLROOM             // long board tests, -DRPLROOM="(30u<<20)"
// Cemu never gives back the data of a program part that was unloaded (switched off in its rpl.cpp), 1-2 MB for every minigame; the console calls the game's
// rplFree. Giving it back here crashes, because Cemu skips the clean-up of the part too. So these blocks go to a roomy heap and long games do not fill heap 0.
// They go into one block taken from heap 7 at the start (loose blocks left no room there, heap 11 is needed by the plaza). Only for
// Teammate Madness: the highway and the island need a free piece of 75-87 MB in heap 7, and there heap 0 has room for the leftovers of a game.
extern void *alloc__6NdHeapSFiUiT1PCcT1(s32,u32,u32,const char*,u32); extern s32 orig_rplAlloc__FiT1PPv(s32,s32,void**); static u32 g_rplAt,g_rplEnd;
s32 hook_rplAlloc__FiT1PPv(s32 size,s32 align,void **out){
    if(!g_rplEnd){ g_rplAt=(u32)alloc__6NdHeapSFiUiT1PCcT1(7,RPLROOM,0x1000,0,0); g_rplEnd=g_rplAt?g_rplAt+RPLROOM:1; }
    u32 a=align>32?align:32,p=(g_rplAt+a-1)&~(a-1); if(!out||!g_rplAt||p+size>g_rplEnd) return orig_rplAlloc__FiT1PPv(size,align,out);
    *out=(void*)p; g_rplAt=p+size; return 0; }
#endif

#ifdef AUTOBOOT       // memory check: who does not get memory from its own heap (each place once), and how full the heaps are
extern void *orig_recoveryAlloc__6NdHeapSFiUiN21PCcT1(s32,u32,s32,s32,const char*,s32); extern void getHeapUsedBlockInfo__6NdHeapSFiPiPUi(s32,s32*,u32*); extern void getHeapFreeBlockInfo__6NdHeapSFiPiPUi(s32,s32*,u32*);
static void heapLog(const char *w){ for(s32 h=0;h<12;h++){ s32 n=0,m=0; u32 a=0,b=0; getHeapUsedBlockInfo__6NdHeapSFiPiPUi(h,&n,&a); getHeapFreeBlockInfo__6NdHeapSFiPiPUi(h,&m,&b);
    if(n||m) TRACE("heap %s %d: used %u KB in %d, free %u KB in %d\n",w,h,a>>10,n,b>>10,m); } }
void *hook_recoveryAlloc__6NdHeapSFiUiN21PCcT1(s32 h,u32 size,s32 al,s32 x,const char *file,s32 line){
    static struct{ u32 key,n; } seen[64]; static s32 num; u32 *sp=__builtin_frame_address(0),lr[8]; s32 i;
    for(i=0;i<8;i++){ sp=(u32*)*sp; if(!sp) break; lr[i]=sp[1]; } for(;i<8;i++) lr[i]=0;
    u32 key=size^lr[1]*31^lr[2]*17^lr[3]*7^h; for(i=0;i<num;i++) if(seen[i].key==key) break;
    if(i<num) seen[i].n++; else if(num<64){ if(!num) heapLog("full"); seen[num++].key=key;
        TRACE("noalloc heap %d size %u align %d %d %s:%d from %08x %08x %08x %08x %08x %08x %08x\n",h,size,al,x,file?file:"-",line,lr[1],lr[2],lr[3],lr[4],lr[5],lr[6],lr[7]); }
    return orig_recoveryAlloc__6NdHeapSFiUiN21PCcT1(h,size,al,x,file,line); }
#endif
