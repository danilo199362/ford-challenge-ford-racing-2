#define FC_RUNTIME
#define WIN32_LEAN_AND_MEAN
#include "Carriera.h"
#include <errno.h>
#define HOOK_COUNT (sizeof hooks / sizeof hooks[0])
#define U(a) (*(DWORD*)(a))

static DWORD expPage,expFocus,expGroup,expCup40;
typedef int (__cdecl *EventFn)(int,void *);
static EventFn expansion;

/* PC 2004: native awards by pilot, including the reserved column zero.
   Use the requested row, not the current driver of the attract-mode demo. */
static const BYTE (*const baseTrophies)[4]=(const BYTE (*)[4])0x79b9e8;
static const BYTE (*const baseShields)[8]=(const BYTE (*)[8])0x79b9a0;
static const BYTE (*const baseCups)[9]=(const BYTE (*)[9])0x79ba14;
#include "Profilo.h"
#include "Gara.h"
#include "MenuNativo.h"
#include "MenuProfilo.h"
#include "Riepilogo.h"
#include "Collezione.h"
/* The second Collection page uses IDs 1..4. Chain it and all other
   modes to the expansion. Both native tint checks use the same credits
   as the summary, including fully imported legacy profiles. */
static int cup40(int id){
    return hasPilot&&usable&&!!(unlock.cupCredits&(1u<<(id-1)));
}
__declspec(naked) static void cupHook40(void){
    __asm {cmp eax,5}
    __asm {je checkedCup}
    __asm {cmp eax,7}
    __asm {jne ordinary}
    __asm {checkedCup: pushad}
    __asm {push eax}
    __asm {call cup40}
    __asm {add esp,4}
    __asm {mov [esp+28],eax}
    __asm {popad}
    __asm {ret}
    __asm {ordinary: jmp dword ptr [expCup40]}
}
/* The expansion writes the last direction BEFORE the native reward check.
   Compare against the pre-race state, so an old flag cannot swallow the
   real first award. Eligibility still belongs to Directions314. */
static int beforePilot40=-1;
static unsigned beforeCups40;
static int previousCup40(int id){
    int pilot=(int)U(0x77c960);
    if(pilot<0||pilot>=3||id<1||id>8)return 0;
    if(!armed&&pilot==beforePilot40&&(id==5||id==7))
        return !!(beforeCups40&(1u<<(id-1)));
    return baseCups[pilot][id];
}
__declspec(naked) static void beforeHook40(void){
    __asm {cmp eax,5}
    __asm {je checkedCup}
    __asm {cmp eax,7}
    __asm {jne ordinary}
    __asm {checkedCup: pushad}
    __asm {push eax}
    __asm {call previousCup40}
    __asm {add esp,4}
    __asm {mov [esp+28],eax}
    __asm {popad}
    __asm {ret}
    __asm {ordinary: push 4e0310h}
    __asm {ret}
}
static int __cdecl fcEvent(int action,void *arg){
    if(action==30){
        beforePilot40=-1;
        if(!armed&&usable&&slot>=0&&slot<3&&U(0x77c960)==slot){
            beforePilot40=slot;
            beforeCups40=verifiedSets40(slot)|legacyCredits(&progress);
            if(unlock.challengeTrophy&&(progress.noticesShown&FinalAward)&&originalComplete(slot))
                beforeCups40|=Checked40;
        }
    }
    if(action==321&&armed&&eventId>=0&&selectedRace.mode==DriftMode)return 0;
    int menu=action==0||action==7||(action>=1&&action<=3);
    if((action==1||action==2)&&mpPage==1&&(!currentPilot()||!(action==1?unlock.complete:unlock.allRewards))){
        if(arg&&haveLabels)memcpy(arg,multiplayerLabels,sizeof multiplayerLabels);
        return 1;
    }
    if(action==55&&!armed&&localMenus&&collecting&&(fePage==3||fePage==21)){
        int button=(int)arg;
        rejectedMode=button>=3&&button<=6&&!modeAllowed(hasPilot&&usable?&unlock:NULL,button+5);
        if(rejectedMode)return 0; /* Do not persist a locked selection. */
    }
    int check=(action==30||action==186)&&configured&&ourRace();
    if(check){DWORD engine=U(0x52cf9c);if(engine&&U(engine+4))U(U(engine+4)+0x6c)=min(raceLevel,3);
        U(addon+0x1f10)=reverseLine(selectedRace)?engineMode(selectedRace):0;U(addon+0x1f28)=raceLevel==4?engineMode(selectedRace):0;}
    if(!armed&&(action==180||action==30||action==186))enforceDifficulty();
    if(action==180&&arg&&!armed&&localMenus&&collecting){
        DWORD *table=arg;
        if(table[0]==37&&table[1]==4&&table[62]==26){
            int level=limitOptions();if(level>0){table[81]=min(table[81],min(level,3));commitCourse();}
        }
    }
    int result=expansion(action,arg);
    if(menu||(action==257||action==270)&&result>=0)mpPage=result;
    if(menu&&result==1&&arg){memcpy(multiplayerLabels,arg,sizeof multiplayerLabels);haveLabels=1;}
    if(check&&action==30){
        DWORD ctx=U(0x52c5d0);Race r=selectedRace;
        int idx=courseIndex(r);int routeOK=idx?U(addon+0x900c)==(DWORD)(addon+0x8900+64*(idx-1)):!U(addon+0x900c)&&!_stricmp((const char*)(ctx+8),tracks[r.track].donor);
        verified=routeOK&&U(ctx)==(DWORD)engineMode(r)&&activeExtra()==extraMode(r)&&U(addon+0x9034)==(DWORD)backingExtra(r)&&(r.mode!=DriftMode||U(addon+0x9e04)==1)&&!!U(addon+0x1e00)==reverseLine(r)&&playerNode&&playerNode==U(ctx+0xc28)&&U(ctx+0x48)==(DWORD)r.laps&&U(ctx+0x58)==(DWORD)(secondCar<0?1:2);
        int grade=driftGrade38(eventId,r,raceLevel);
        if(verified&&grade){
            int goal=expansion(326,(void*)grade);
            char detail[128];
            sprintf_s(detail,sizeof detail,"FC%02d Drift offroad level=%d confirmed target=%d",eventId+1,grade,goal);
            logLine(detail);
        }
        char line[180];sprintf_s(line,sizeof line,"Grid %s %s mode=%lu seats=%lu laps=%lu route=%d direction=%lu: %s",cars[r.car].id,tracks[r.track].id,U(ctx),U(ctx+0x58),U(ctx+0x48),idx,U(addon+0x1e00),verified?"verified":"unexpected");logLine(line);
    }
    return result;
}
static int connectExpansion(void){
    if(addon)return 1;
    EventFn original=(EventFn)GetProcAddress(GetModuleHandleW(L"FR2X82.dll"),"Event");if(!original)return 0;
    static const DWORD bridgeCalls[][2]={{0x4384dd,0x77580},{0x43851e,0x77620},{0x49bc57,0x4c00},{0x409d9f,0x860}};
    BYTE *base=NULL;
    for(int i=0;i<sizeof bridgeCalls/sizeof bridgeCalls[0];i++){
        DWORD at=bridgeCalls[i][0];BYTE *candidate=(BYTE*)(at+4+U(at)-bridgeCalls[i][1]);
        MEMORY_BASIC_INFORMATION mem;
        if(!VirtualQuery(candidate+0x1000,&mem,sizeof mem)||mem.AllocationBase!=candidate||mem.State!=MEM_COMMIT||
           (mem.Protect!=PAGE_READWRITE&&mem.Protect!=PAGE_EXECUTE_READWRITE))continue;
        if(U(candidate+0x1000)==(DWORD)original){base=candidate;break;}
    }
    if(!base){static int reported;if(!reported++){logLine("Expansion event interface unavailable");}return 0;}
    expansion=original;addon=base;
    if(InterlockedCompareExchangePointer((void* volatile*)(base+0x1000),fcEvent,original)!=(void*)original){addon=NULL;expansion=NULL;return 0;}
    if(!bindSelector())logLine("Unexpected difficulty selector; fallback menu guard active");
    if(!profileHooks())logLine("Unexpected garage or track bindings; check installation");
    logLine("Expansion event interface connected");return 1;
}
/* Native, single-OK information box. Only attach it to a stable, focused
   single-player menu. A pending reward also survives quitting after the race. */
static void showCareerAward(int page){
    if(!hasPilot||!usable||U(0x52c838)!=4)return;
    if(armed&&claimed&&slot==raceSlot&&prizes40.count&&
       prizes40.entries[prizes40.count-1].type==Trophy40&&!(progress.noticesShown&ChallengeAward)&&
       (prizes40.next<prizes40.count||U(0x79b990)<U(0x79b824)))return;
    if(page!=19&&page!=20&&page!=2&&page!=3&&page!=14&&page!=45)return;
    int award=nextNotice(&progress,&unlock);
    int expert=unlock.expert&&slot>=0&&slot<3&&pendingExpert[slot];
    if((!award&&!expert)||expansion(13,NULL))return;
    DWORD focus=U(0x52c730);
    if(!focus||U(0x52cadc)||!U(0x52caf0)||!U(0x52cb00)||!U(0x52caf8)||
       !U(0x52cafc)||!U(0x52cae8)||!U(0x52caf4))return;
    if(expert&&award!=ChallengeAward)award=0;
    const wchar_t *message=expert&&award==ChallengeAward?fcText(L"Congratulazioni! Hai conquistato il trofeo Ford Challenge e sbloccato la modalità Super difficile."):
        expert?fcText(L"Congratulazioni! Hai vinto tutte le sfide a Difficile e sbloccato la modalità Super difficile."):
        award==ChallengeAward?fcText(L"Congratulazioni! Hai conquistato il trofeo Ford Challenge."):
        award==CollectionAward?fcText(L"Congratulazioni! Hai conquistato il trofeo Ford Collection."):
        fcText(L"Congratulazioni! Hai conquistato il trofeo finale e la medaglia Leggenda Ford.");
    __asm {mov eax,message}
    __asm {mov ecx,481fc0h}
    __asm {call ecx}
    if(U(0x52cadc)==focus){
        if(expert)pendingExpert[slot]=0;
        if(award){progress.noticesShown|=(BYTE)award;dirty=1;saveNow();}
    }
}
static int handlePage(int id){
    if(!connectExpansion())return 0;
    tickMenus(id);
    showCareerAward(id);
    if(id==17&&briefingEvent>=0)return handleBriefing();
    int local=id==2;
    DWORD ctx=U(0x52c5d0);
    if(!local||browser.board&&browser.board!=id){
        if(browser.board){browser.board=0;themeButton=0;releaseImages();}
        if(armed&&(id==14||id==41))resetRace();
        if(!local)return 0;
    }
    if(!browser.board){
        if(U(0x52c838)!=3||(U(ctx+0xc48)!=1&&U(ctx+0xc48)!=2))return 0;
        if(armed)resetRace();
        int seats=1;
        __asm {mov eax,ctx}
        __asm {mov edx,seats}
        __asm {mov ecx,470100h}
        __asm {call ecx}
        U(0x52c724)=1;
        memset(&browser,0,sizeof browser);browser.board=id;boardPilot=currentPilot();
        visibleCount=0;themeButton=0;
        /* A new driver may inherit the previous driver's last closed group.
           Living Legends starts with the available Ford '49 (FC02). */
        if((boardPilot&&!unlock.complete&&!returnToMatrix)||U(ctx+0xc18)<1||U(ctx+0xc18)>7)U(ctx+0xc18)=3;
        char info[110];sprintf_s(info,sizeof info,"Challenge pilot=%d ready=%d local=%d wins=%d starters=%d%d%d",
            slot+1,boardPilot,localCareer,unlock.complete,boardPilot&&openRace(&unlock,0),
            boardPilot&&openRace(&unlock,1),boardPilot&&openRace(&unlock,2));logLine(info);
        U(ctx+0xc1c)=0;
        DWORD args=ctx+0x80;
        __asm {mov eax,2}
        __asm {mov edx,args}
        __asm {mov ecx,475dc0h}
        __asm {call ecx}
        if(returnToMatrix){restoreBriefingSelection();returnToMatrix=0;}
    }else if(briefingEvent>=0||U(0x52c838)==1){
        closeNative(briefingEvent>=0);releaseImages();
    }
    if(browser.board&&U(0x52c838)==4)pulseTheme();
    return 1;
}
__declspec(naked) static void pageHook(void){
    __asm {pushfd}
    __asm {pushad}
    __asm {push eax}
    __asm {call handlePage}
    __asm {add esp,4}
    __asm {test eax,eax}
    __asm {popad}
    __asm {jz regular}
    __asm {popfd}
    __asm {ret}
    __asm {regular: popfd}
    __asm {jmp dword ptr [expPage]}
}
__declspec(naked) static void attractHook(void){
    /* The menu has a live background track. FR2 leaves that scene through
       its normal 1 -> 4 / 3 -> 5 transition before allocating the race. */
    __asm {cmp armed,0}
    __asm {je native}
    __asm {push ecx}
    __asm {mov ecx,52c5d0h}
    __asm {mov ecx,[ecx]}
    __asm {mov ecx,[ecx+0c48h]}
    __asm {dec ecx}
    __asm {cmp ecx,2}
    __asm {pop ecx}
    __asm {ja skip}
    __asm {native: push 46b730h}
    __asm {skip: ret}
}
__declspec(naked) static void difficultyHook(void){
    __asm {cmp armed,0}
    __asm {je native}
    __asm {cmp configured,0}
    __asm {je native}
    __asm {cmp eventId,0}
    __asm {jl native}
    __asm {mov eax,slot}
    __asm {cmp eax,raceSlot}
    __asm {jne native}
    __asm {mov eax,raceLevel}
    __asm {cmp eax,3}
    __asm {jbe done}
    __asm {mov eax,3}
    __asm {done: ret}
    __asm {native: push 470f70h}
    __asm {ret}
}
/* The native reward queue holds ten 36-byte records. FR2 builds one
   mode record (type 7) with the Racing icon for all expansion modes.
   Keep the game's own sequence, appearance, sounds and translated headings. */
static void bindRewards(void){
    if(levelBeforeWin<0||!claimed||slot!=raceSlot||!playerNode||eventId<0||eventId>=NR)return;
    DWORD count=U(0x79b820);
    if(count>NoticeLimit)return;
    if(upgradePage39.kind){
        if(addUpgrade39((RewardPage*)0x79b828,&U(0x79b820),&U(0x79b824),&upgradePage39))
            logLine("Added missing vehicle grade page");
        upgradePage39.kind=0;
    }
    static TrackNotice trackNotice;
    Race event=races[eventId];
    int trackPage=bindTrackNotice(&trackNotice,(RewardPage*)0x79b828,&U(0x79b820),
                                 &U(0x79b824),event,reward.oldLayout);
    if(reward.mode==DriftMode&&unlock.mode[DriftMode])
        bindDriftNotice((RewardPage*)0x79b828,&U(0x79b820),&U(0x79b824),reward.oldMode);
    count=U(0x79b820);
    if(trackPage){
        char info[112];
        sprintf_s(info,sizeof info,"FC%02d track reward %s rev=%d picture=%s",
            eventId+1,tracks[event.track].id,event.rev,trackNotice.picture);
        logLine(info);
    }
    DWORD car=nodeData(playerNode);
    int types=0;
    for(DWORD i=0;i<count;i++){
        DWORD entry=0x79b828+i*36;
        DWORD kind=U(entry);
        if(U(entry+24)!=1)continue;
        if(kind==1){
            /* The player can finish Relay in a different car. */
            carArt39((RewardPage*)entry,reward.car,(const char*)(car+0x3c),U(car+0x38),*(BYTE*)car);
        }
        if(kind==7&&extraRewardName)
            U(entry+8)=(DWORD)extraRewardIcon(reward.mode);
        if(kind<10)types|=1<<kind;
    }
    /* FR2's before/after readers both see the updated mod rank. Add the
       promotion here from the actual pre-win snapshot, once per win. */
    if(earnedNow.medal||earnedNow.token){
        int medal=earnedNow.medal,token=earnedNow.token;
        int n=appendAwards(&earnedNow,(RewardPage*)0x79b828,&U(0x79b820),&U(0x79b824),(const MedalArt*)0x52c220);
        char info[112];sprintf_s(info,sizeof info,"FC%02d points=%d promotion=%d token=%s pages=%d",
            eventId+1,unlock.challengePoints,medal,token?earnedNow.picture:"-",n);logLine(info);
    }
    int added=insertChallenges(&opened,(RewardPage*)0x79b828,&U(0x79b820),&U(0x79b824));
    char line[160];
    sprintf_s(line,sizeof line,"FC%02d notices car=%d track=%d mode=%d grade=%d newChallenges=%d/%d",
        eventId+1,!!(types&2),!!(types&512),!!(types&128),reward.level,added,opened.count);
    logLine(line);
    for(int i=0;i<added;i++){
        int id=opened.events[i];Race r=races[id];
        sprintf_s(line,sizeof line,"New challenge FC%02d car=%s track=%s rev=%d mode=%d",
            id+1,cars[r.car].id,tracks[r.track].id,r.rev,r.mode);
        logLine(line);
    }
    opened.count=0;
}
/* FR2 can bypass its whole reward list on a replay. At the first
   page check, consume only a saved, still-pending career upgrade. */
static void checkUpgrade39(void){
    if(!armed||!claimed||slot!=raceSlot||eventId<0||eventId>=NR)return;
    if(upgradePage39.kind&&
       startUpgrade39((RewardPage*)0x79b828,&U(0x79b820),&U(0x79b824),&U(0x79b990),&upgradePage39))
        logLine("Restored vehicle grade page after skipped reward list");
    upgradePage39.kind=0;
    int n=append40(&prizes40,(RewardPage*)0x79b828,&U(0x79b820),&U(0x79b824),&U(0x79b990));
    for(int i=prizes40.next-n;i<prizes40.next;i++){
        char info[96];
        sprintf_s(info,sizeof info,"FC%02d pilot=%d new prize %s",eventId+1,slot+1,prizes40.entries[i].picture);
        logLine(info);
    }
}
__declspec(naked) static void checkUpgradeHook39(void){
    __asm {pushfd}
    __asm {pushad}
    __asm {call checkUpgrade39}
    __asm {popad}
    __asm {popfd}
    __asm {push 4df7f0h}
    __asm {ret}
}
static const DWORD nativeRewardList=0x4df000;
__declspec(naked) static void rewardListHook(void){
    __asm {call dword ptr [nativeRewardList]}
    __asm {pushfd}
    __asm {pushad}
    __asm {call bindRewards}
    __asm {popad}
    __asm {popfd}
    __asm {ret}
}
__declspec(naked) static void rewardModeHook(void){
    __asm {cmp modeBeforeWin,0}
    __asm {jl native}
    __asm {mov eax,modeBeforeWin}
    __asm {ret}
    __asm {native: push 4e0160h}
    __asm {ret}
}
__declspec(naked) static void rewardModeWriteHook(void){
    /* All four new modes share Racing's index in FR2. Their own
       progression is already saved by victory(). */
    __asm {cmp extraRewardName,0}
    __asm {je native}
    __asm {ret}
    __asm {native: push 4dff30h}
    __asm {ret}
}
__declspec(naked) static void rewardGradeHook(void){
    /* This call normally copies an empty subtitle into a 64-wide-char
       buffer. Keep the localized main heading and add the earned levels. */
    __asm {cmp levelBeforeWin,0}
    __asm {jl native}
    __asm {mov edx,[ebp-18h]}
    __asm {cmp dword ptr [edx],9}
    __asm {jne vehicle}
    __asm {cmp dword ptr [edx+20],TrackTag}
    __asm {jne native}
    __asm {mov edx,[edx+12]}
    __asm {push 4e16f0h}
    __asm {ret}
    __asm {vehicle: cmp dword ptr [edx],1}
    __asm {jne native}
    __asm {lea edx,rewardGrades}
    __asm {push 4e16f0h}
    __asm {ret}
    __asm {native: push 401900h}
    __asm {ret}
}
__declspec(naked) static void rewardDifficultyHook(void){
    __asm {cmp levelBeforeWin,0}
    __asm {jl native}
    __asm {mov eax,reward.level}
    __asm {ret}
    __asm {native: jmp difficultyHook}
}
__declspec(naked) static void rewardLevelHook(void){
    __asm {cmp levelBeforeWin,0}
    __asm {jl native}
    __asm {mov eax,levelBeforeWin}
    __asm {ret}
    __asm {native: push 4e0180h}
    __asm {ret}
}
__declspec(naked) static void rewardNextHook(void){
    /* Suppress the old schedule only. bindRewards adds the actual new cards. */
    __asm {cmp levelBeforeWin,0}
    __asm {jl native}
    __asm {mov eax,1}
    __asm {ret}
    __asm {native: push 4e0180h}
    __asm {ret}
}
static const wchar_t *__cdecl tokenHeading(const RewardPage *page){
    int type=page->value[0];
    if(type==Trophy40&&slot==raceSlot&&usable&&unlock.challengeTrophy&&!(progress.noticesShown&ChallengeAward)){
        progress.noticesShown|=ChallengeAward;
        dirty=1;saveNow();
    }
    return heading40(type);
}
__declspec(naked) static void rewardHeadingHook(void){
    __asm {push edx}
    __asm {mov edx,[ebp-14h]}
    __asm {cmp dword ptr [edx],5}
    __asm {jne ordinary}
    __asm {cmp dword ptr [edx+20],TokenTag}
    __asm {jne ordinary}
    __asm {push ecx}
    __asm {push edx}
    __asm {call tokenHeading}
    __asm {add esp,4}
    __asm {pop ecx}
    __asm {pop edx}
    __asm {ret}
    __asm {ordinary: pop edx}
    __asm {push 4b4620h}
    __asm {ret}
}
__declspec(naked) static void rewardNameHook(void){
    __asm {cmp levelBeforeWin,0}
    __asm {jl native}
    __asm {push edx}
    __asm {mov edx,[ebp-18h]}
    __asm {cmp dword ptr [edx],5}
    __asm {jne checkChallenge}
    __asm {cmp dword ptr [edx+20],TokenTag}
    __asm {jne standardName}
    __asm {mov edx,[edx+32]}
    __asm {jmp resolve}
    __asm {checkChallenge: cmp dword ptr [edx],2}
    __asm {jne notChallenge}
    __asm {cmp dword ptr [edx+20],ChallengeTag}
    __asm {jne standardName}
    __asm {mov edx,[edx+32]}
    __asm {jmp resolve}
    __asm {notChallenge: cmp dword ptr [edx],9}
    __asm {jne notTrack}
    __asm {cmp dword ptr [edx+20],TrackTag}
    __asm {jne standardName}
    __asm {mov edx,[edx+32]}
    __asm {jmp resolve}
    __asm {notTrack: cmp dword ptr [edx],7}
    __asm {je modeName}
    __asm {cmp dword ptr [edx],1}
    __asm {jne standardName}
    __asm {mov edx,importedRewardName}
    __asm {jmp resolve}
    __asm {modeName: mov edx,extraRewardName}
    __asm {resolve: test edx,edx}
    __asm {jz standardName}
    __asm {mov eax,edx}
    __asm {pop edx}
    __asm {ret}
    __asm {standardName: pop edx}
    __asm {native: push 4b4620h}
    __asm {ret}
}
/* The stock type 2 subtitle dereferences a fixed car -> challenge table.
   For our cards copy the actual mode and track to the same 64-WCHAR local,
   resuming at the native subtitle setter. Stock cards keep their lookup. */
__declspec(naked) static void challengeSubtitleHook(void){
    __asm {push edx}
    __asm {mov edx,[ebp-18h]}
    __asm {cmp dword ptr [edx+20],ChallengeTag}
    __asm {jne original}
    __asm {mov edx,[edx+12]}
    __asm {lea eax,[ebp-98h]}
    __asm {mov ecx,4e16f0h}
    __asm {call ecx}
    __asm {pop edx}
    __asm {mov dword ptr [esp],4847d3h}
    __asm {ret}
    __asm {original: pop edx}
    __asm {push 48bed0h}
    __asm {ret}
}
/* Acknowledging a new card must not unlock an unrelated original car.
   Only the tagged pages have already been persisted by victory(). */
__declspec(naked) static void challengeAcknowledgeHook(void){
    __asm {push edx}
    __asm {imul edx,dword ptr ds:[79b990h],36}
    __asm {cmp dword ptr [edx+79b83ch],ChallengeTag}
    __asm {pop edx}
    __asm {jne original}
    __asm {ret}
    __asm {original: push 4dff10h}
    __asm {ret}
}
/* Synthetic track pages are display-only. Preserve the native write
   for an original page already queued by FR2. */
__declspec(naked) static void trackAcknowledgeHook(void){
    __asm {push edx}
    __asm {imul edx,dword ptr ds:[79b990h],36}
    __asm {cmp dword ptr [edx+79b83ch],TrackTag}
    __asm {pop edx}
    __asm {jne original}
    __asm {ret}
    __asm {original: push 4dffd0h}
    __asm {ret}
}
__declspec(naked) static void rewardWriteHook(void){
    __asm {cmp importedRewardName,0}
    __asm {je native}
    __asm {ret}
    __asm {native: push 4dff70h}
    __asm {ret}
}
typedef struct {DWORD site,original;void *fn;BYTE opcode;} Hook;
/* CALL and JMP use a relative target. PUSH and MOV carry absolute pointers. */
static DWORD hookBase(const Hook *h){return !h->opcode||h->opcode==0xe9?h->site+5:0;}
static const Hook hooks[]={
    {0x46ca95,0x4e10b0,recordScreenHook},
    {0x4e1165,0x46cdd0,recordCandidateHook},{0x4e1277,0x4e0d90,recordInsertHook},
    {0x485a93,0x4dfec0,summaryCarTotal},{0x485a9b,0x4dfef0,summaryModeTotal},{0x485aa3,0x4dfee0,summaryTrackTotal},
    {0x485ab8,0x4724a0,summaryCars},{0x485ac5,0x4724a0,summaryModes},{0x485ad2,0x4724a0,summaryTracks},
    {0x4df4be,0x4e0310,beforeHook40},
    {0x488544,0x4e0310,cupHook40},{0x488c0f,0x4e0310,cupHook40},
    {0x488740,0x4e02d0,primaryTrophyHook},{0x488c66,0x4e02d0,primaryTrophyHook},
    {0x4df54e,0x4e02d0,skipStockTrophy},{0x4df695,0x4e02d0,skipStockTrophy},{0x4df72d,0x4e02d0,skipStockTrophy},
    {0x485aab,0x4dff00,summaryTrophyTotal},{0x485ada,0x473010,summaryTrophiesHook},{0x485b20,0x473040,trophyPercentHook},
    {0x485bee,0x4731c0,rankPercentHook},{0x473cfb,0x4731c0,rankPercentHook},
    {0x485c20,0x472430,careerRankHook},{0x485c4a,0x472430,careerRankHook},{0x473ce8,0x472430,careerRankHook},
    {0x4e02b3,0x472430,careerRankHook},{0x4df314,0x472430,careerRankHook},{0x4df31b,0x4733f0,recalculateRankHook},
    {0x485e54,0x4730c0,summaryPercentHook},
    {0x4afa42,0x46d1c0,eliminationDetailHook},{0x4afb3c,0x46d1c0,eliminationDetailHook},
    {0x4afa00,0x4b0050,eliminationOrderHook},
    {0x483e4b,0x483684,duelResultHook,0xe9},
    {0x48016e,0x480240,briefingShowHook,0xba},
    {0x480262,0x46ccc0,briefingContextHook},{0x4802d2,0x46cdd0,briefingModeHook},
    {0x4802e6,0x470f70,briefingDifficultyHook},
    {0x478f4b,0x458f50,newChallenge},{0x479480,0x46cd40,themesHook},{0x479dd0,0x458e60,currentTheme},
    {0x487ddc,0x488130,trophyGroupHook,0xba},{0x487ec2,0x488990,trophyFocusHook,0x68},
    {0x48824e,0x4e02f0,shieldHook},{0x488a6f,0x4e02f0,shieldHook},
    {0x47a36d,0x4e0160,modeHook},{0x47a622,0x4e0160,modeHook},{0x47a6b6,0x4e0160,modeConfirmHook},
    {0x47953b,0x4d20b0,listHook},{0x4795c7,0x474580,imageHook},
    {0x479601,0x4e0140,openHook},{0x479612,0x4e0180,levelHook},{0x47a0d1,0x4e0140,openHook},
    {0x479076,0x479920,focusHook,0x68},{0x47907d,0x479c90,chooseHook,0x68},
    {0x484e9e,0x484ee0,initialOptionsHook},
    {0x46c4ba,0x46c5d0,pageHook},{0x46fd31,0x48b490,parseHook},
    {0x46c13a,0x46b730,attractHook},
    /* The custom briefing consumes the confirmation before the stock profile
       setter. Keep the driver's preferred level intact and use the selected
       race level at the native AI, objective, result and reward readers. */
    {0x49d7c5,0x470f70,difficultyHook},{0x49dddd,0x470f70,difficultyHook},
    {0x4a7730,0x470f70,difficultyHook},{0x4aa838,0x470f70,difficultyHook},
    {0x4aee75,0x470f70,difficultyHook},{0x4af5e0,0x470f70,difficultyHook},
    {0x4b03be,0x470f70,difficultyHook},{0x4b0f7e,0x470f70,difficultyHook},
    {0x4b13ec,0x470f70,difficultyHook},{0x4b15e6,0x470f70,difficultyHook},
    {0x4b1932,0x470f70,difficultyHook},{0x4b1b6e,0x470f70,difficultyHook},
    {0x483461,0x470f70,difficultyHook},{0x4842a1,0x470f70,rewardDifficultyHook},
    {0x46c259,0x4df7f0,checkUpgradeHook39},{0x4841cb,0x4df7f0,checkUpgradeHook39},
    {0x46c239,0x4df000,rewardListHook},{0x4df1a7,0x4e0160,rewardModeHook},
    {0x4df916,0x4dffd0,trackAcknowledgeHook},
    {0x4df906,0x4dff30,rewardModeWriteHook},{0x4848aa,0x401900,rewardGradeHook},
    {0x4df09f,0x4e0180,rewardLevelHook},{0x4df243,0x4e0180,rewardNextHook},
    {0x48479f,0x48bed0,challengeSubtitleHook},{0x4df8f6,0x4dff10,challengeAcknowledgeHook},
    {0x48462d,0x4b4620,rewardHeadingHook},
    {0x484748,0x4b4620,rewardNameHook},{0x4df8e6,0x4dff70,rewardWriteHook},
    {0x4df08f,0x470f70,rewardDifficultyHook},{0x4dff7f,0x470f70,difficultyHook},
    {0x46d90d,0x470520,resetHook},{0x47d869,0x470520,resetHook},
    {0x4af5b2,0x46cf60,resultHook},{0x4afed0,0x46cf60,resultHook},{0x4b0820,0x46cf60,resultHook},{0x4b0cd0,0x46cf60,resultHook},
    {0x4b1395,0x46cf60,resultHook},{0x4b18e2,0x46cf60,resultHook},{0x4b1f70,0x46cf60,resultHook},{0x4b24f7,0x46cf60,resultHook}
};
/* Initialize the installed companion first in either ASI enumeration order.
   It owns the entire Collection. Chain only the shared front-end callbacks.
   Neither module changes the other module's code or private storage. */
static HMODULE startCollection(const wchar_t *dir){
    wchar_t file[MAX_PATH];
    if(_snwprintf_s(file,MAX_PATH,_TRUNCATE,L"%ls\\plugins\\FR2Collection311.asi",dir)<0)return NULL;
    HMODULE h=GetModuleHandleW(file);
    if(!h)h=LoadLibraryW(file);
    if(!h)return NULL;
    void (__cdecl *start)(void)=(void (__cdecl *)(void))GetProcAddress(h,"InitializeASI");
    if(!start)return NULL;
    start();
    return h;
}
static int acceptTarget(HMODULE h,DWORD at,DWORD actual,DWORD original){
    DWORD *chain=at==0x46c4ba?&expPage:at==0x487ddc?&expGroup:at==0x487ec2?&expFocus:
        (at==0x488544||at==0x488c0f)?&expCup40:
        (at==0x46d90d||at==0x47d869)?&expReset:NULL;
    if(!chain)return actual==original;
    MEMORY_BASIC_INFORMATION mem;
    if(!VirtualQuery((void*)actual,&mem,sizeof mem)||mem.AllocationBase!=h||
       mem.State!=MEM_COMMIT||(*chain&&*chain!=actual))return 0;
    *chain=actual;
    return 1;
}
__declspec(dllexport) void __cdecl InitializeASI(void){
    if((DWORD)GetModuleHandleW(NULL)!=0x400000||GetModuleHandleW(NULL)!=GetModuleHandleW(L"fr2.exe"))return;
    static LONG once;if(InterlockedExchange(&once,1))return;
    wchar_t gameDir[MAX_PATH];DWORD len=GetModuleFileNameW(NULL,gameDir,MAX_PATH);
    if(!len||len>=MAX_PATH)return;
    wchar_t *tail=wcsrchr(gameDir,L'\\');if(!tail)return;*tail=0;
    if(!SetCurrentDirectoryW(gameDir)||!initCareerStorage(gameDir))return;
    if(localCareer)logLine("User storage active for this installation.");
    HMODULE collection=startCollection(gameDir);
    if(!collection){logLine("Collection 3.1.3 unavailable");return;}
    DWORD pages[HOOK_COUNT],old[HOOK_COUNT],count=0,tmp;
    for(int i=0;i<HOOK_COUNT;i++){
        DWORD at=hooks[i].site;
        DWORD operand=U(at+1);
        BYTE opcode=hooks[i].opcode?hooks[i].opcode:0xe8;
        if(*(BYTE*)at!=opcode||!acceptTarget(collection,at,hookBase(&hooks[i])+operand,hooks[i].original)){logLine("Unsupported game call; campaign not installed in memory");return;}
    }
    int ready=1;
    for(int i=0;i<HOOK_COUNT;i++){
        DWORD pg=hooks[i].site&~4095u;int j=0;for(;j<(int)count&&pages[j]!=pg;j++);
        if(j!=(int)count)continue;
        if(!VirtualProtect((void*)pg,4096,PAGE_EXECUTE_READWRITE,&old[count])){ready=0;break;}pages[count++]=pg;
    }
    if(ready){for(int i=0;i<HOOK_COUNT;i++)U(hooks[i].site+1)=(DWORD)hooks[i].fn-hookBase(&hooks[i]);
        FlushInstructionCache(GetCurrentProcess(),NULL,0);logLine("Ford Challenge 0.8.40 loaded");}
    for(DWORD j=0;j<count;j++)VirtualProtect((void*)pages[j],4096,old[j],&tmp);
}

